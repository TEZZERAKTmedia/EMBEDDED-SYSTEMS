#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_log.h"

#include "esp_nimble_hci.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

#define TAG "DOCKING"

// === SERVO CONFIG ===
#define SERVO_PIN        18
#define SERVO_CHANNEL    LEDC_CHANNEL_0
#define SERVO_TIMER      LEDC_TIMER_0
#define SERVO_MIN_US     500
#define SERVO_MAX_US     2400
#define SERVO_FREQ_HZ    50

// === IR SENSORS ===
#define MAIN_IR_SENSOR   4
#define PRECISION_IR_L   5
#define PRECISION_IR_R   6

static int angle = 0;
static bool docking_active = false;

// --- BLE Docking Status characteristic handle ---
static uint16_t docking_status_handle;

// === Helper: notify central ===
static void notify_status(const char *msg) {
    struct os_mbuf *om = ble_hs_mbuf_from_flat(msg, strlen(msg));
    ble_gatts_notify_custom(0, docking_status_handle, om);
    ESP_LOGI(TAG, "BLE Notify: %s", msg);
}

// --- Servo control ---
void set_servo_angle(int angle) {
    if (angle < 0) angle = 0;
    if (angle > 180) angle = 180;

    int duty_us = SERVO_MIN_US + (angle * (SERVO_MAX_US - SERVO_MIN_US) / 180);
    int duty_val = (duty_us * (1 << 13)) / (1000000 / SERVO_FREQ_HZ);

    ledc_set_duty(LEDC_HIGH_SPEED_MODE, SERVO_CHANNEL, duty_val);
    ledc_update_duty(LEDC_HIGH_SPEED_MODE, SERVO_CHANNEL);
}

// --- Docking task ---
void docking_task(void *pv) {
    ESP_LOGI(TAG, "Docking task started");
    docking_active = true;

    // === COARSE SCAN ===
    while (docking_active) {
        for (angle = 0; angle <= 180; angle += 5) {
            set_servo_angle(angle);
            vTaskDelay(pdMS_TO_TICKS(100));
            if (gpio_get_level(MAIN_IR_SENSOR) == 0) goto LOCKED;
        }
        for (angle = 180; angle >= 0; angle -= 5) {
            set_servo_angle(angle);
            vTaskDelay(pdMS_TO_TICKS(100));
            if (gpio_get_level(MAIN_IR_SENSOR) == 0) goto LOCKED;
        }
    }

LOCKED:
    ESP_LOGI(TAG, "Homing beacon detected at angle %d", angle);
    set_servo_angle(angle);

    notify_status("COARSE_LOCK");

    // === FINE ALIGNMENT ===
    while (1) {
        int left  = gpio_get_level(PRECISION_IR_L);
        int right = gpio_get_level(PRECISION_IR_R);

        if (left == 0 && right == 0) {
            ESP_LOGI(TAG, "Precision lock achieved");
            notify_status("PRECISION_LOCK");
            notify_status("DOCKED");
            break;
        } else if (left == 0) {
            ESP_LOGI(TAG, "Adjusting right");
            set_servo_angle(angle += 2);
            notify_status("ADJUST_RIGHT");
        } else if (right == 0) {
            ESP_LOGI(TAG, "Adjusting left");
            set_servo_angle(angle -= 2);
            notify_status("ADJUST_LEFT");
        } else {
            ESP_LOGI(TAG, "Searching for alignment...");
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }

    docking_active = false;
    ESP_LOGI(TAG, "Docking task completed");
    vTaskDelete(NULL);
}

// --- BLE GATT callbacks ---
static int docking_status_cb(uint16_t conn_handle, uint16_t attr_handle,
                             struct ble_gatt_access_ctxt *ctxt, void *arg) {
    if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        const char *status = "IDLE";
        os_mbuf_append(ctxt->om, status, strlen(status));
    }
    return 0;
}

static const struct ble_gatt_svc_def gatt_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(0x180A), // Device Info service
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                .uuid = BLE_UUID16_DECLARE(0x2A58), // Docking Status
                .access_cb = docking_status_cb,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &docking_status_handle,
            },
            {0}
        },
    },
    {0}
};

static int gap_event(struct ble_gap_event *event, void *arg) {
    if (event->type == BLE_GAP_EVENT_CONNECT) {
        ESP_LOGI(TAG, "Central connected");
    } else if (event->type == BLE_GAP_EVENT_DISCONNECT) {
        ESP_LOGI(TAG, "Central disconnected, restart advertising");
        ble_gap_adv_start(BLE_OWN_ADDR_PUBLIC, NULL, BLE_HS_FOREVER, NULL, gap_event, NULL);
    }
    return 0;
}

static void start_adv(void) {
    struct ble_gap_adv_params adv = {0};
    adv.conn_mode = BLE_GAP_CONN_MODE_UND;
    adv.disc_mode = BLE_GAP_DISC_MODE_GEN;
    ble_gap_adv_start(BLE_OWN_ADDR_PUBLIC, NULL, BLE_HS_FOREVER, &adv, gap_event, NULL);
}

// --- Command handler ---
void docking_command_received(const char *cmd) {
    if (strcmp(cmd, "START_DOCKING") == 0 && !docking_active) {
        xTaskCreate(docking_task, "docking_task", 4096, NULL, 5, NULL);
    }
}

// --- Main entry ---
void host_task(void *param) {
    nimble_port_run();
    nimble_port_freertos_deinit();
}

void app_main(void) {
    ESP_LOGI(TAG, "Initializing docking system...");

    // Servo setup
    ledc_timer_config_t timer_conf = {
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_13_BIT,
        .timer_num = SERVO_TIMER,
        .freq_hz = SERVO_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&timer_conf);

    ledc_channel_config_t channel_conf = {
        .gpio_num = SERVO_PIN,
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .channel = SERVO_CHANNEL,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = SERVO_TIMER,
        .duty = 0,
        .hpoint = 0
    };
    ledc_channel_config(&channel_conf);

    // IR sensor GPIOs
    gpio_reset_pin(MAIN_IR_SENSOR);
    gpio_set_direction(MAIN_IR_SENSOR, GPIO_MODE_INPUT);
    gpio_reset_pin(PRECISION_IR_L);
    gpio_set_direction(PRECISION_IR_L, GPIO_MODE_INPUT);
    gpio_reset_pin(PRECISION_IR_R);
    gpio_set_direction(PRECISION_IR_R, GPIO_MODE_INPUT);

    // Init BLE
    nvs_flash_init();
    esp_nimble_hci_and_controller_init();
    nimble_port_init();

    ble_svc_gap_device_name_set("ESP32-DOCK");
    ble_svc_gap_init();
    ble_svc_gatt_init();
    ble_gatts_count_cfg(gatt_svcs);
    ble_gatts_add_svcs(gatt_svcs);

    ble_hs_cfg.sync_cb = start_adv;
    nimble_port_freertos_init(host_task);

    ESP_LOGI(TAG, "Initialization complete. Awaiting commands...");
    docking_command_received("START_DOCKING"); // auto-start for testing
}



//Reverse a string in place
#include <stdio.h>
#include <string.h>

void reverseString(char *s) {
    int left = 0;
    int right = strlen(s) -1;
    while (left < right) {
        char tmp = s[left];
        s[left] = s[right];
        s[right] = tmp;
        left++;
        right--;
    }
}

int main() {
    char str[] = "Hello World";
    reverseString(str);
    printf("Reversed: %s\n", str);
    return 0;
}

// ----MEDIUM LEVEL ------

// Pointers and Memory 
#include <stdio.h>

char* myStrcpy(char *dest, const char *src) {
    char *ptr = dest;
    while ((*ptr++ = *src++)) {

    }
    return dest;
}

int main() {
    char src[] = "Helllo ESP32";
    char dest[50];
    myStrcpy(dest, src);
    printf("Copied: %s\n", dest);
    return 0;

}


// ----HARD LEVEL ------
// Structs and Algorithims

#include <stdio.h>
#include <stdlib.h>

typdef struct Node {
    int val;
    struct Node *next;
} Node;

Node* reversList(Node* head) {
    Node *prev = NULL, *curr = head;
    while (curr) {
        Node *prev = NULL, *curr = head;
        while (curr) {
            Node *next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        return prev;
    }
}

int main() {
    Node *head = malloc(sizeof(Node));
    head->val = 1;
    head->next = malloc(sizeof(Node));
    head->next->val = 2;
    head->next->next = malloc(sizeof(Node));
    head->next->next-> val = 3;
    head->next->next->next = NULL;

    head = reverseList(head);

    Node *p = head;
    while (p) {
        printf("%d", p-val);
        p = p->next;
    }
    return 0;
}


// ---- Easy – Encode a Command Packet ----

#include <stdio.h>
#include <stdint.h>

#define START_BYTE 0xAA
#define CMD_UNLOCK 0x01

uint8_t buldUnlockPacket(uint8_t *buf, uint8_t vehicle_id) {
    buf[0] = START_BYTE;


}


#include <stdio.h>
#include <stdint.h>

void reverse_range (char *s, int left, int right) {
    while (left < right) {
        char tmp [] = s[left]
        s[left] = s[right]
        s[right] = tmp;
        left++;
        right--;
    }
}

void reverse_word(char s*) {
    int n = strlen(s);
    reverse_range(s, 0, n-1);
    int start = 0;
    for (int i = 0; i <= n; i++) {
        if (s[i] == ' ' || s[i] == '\0') {
            reverse_range(s, start, i-1);
            start = i+1;

        }
    }
}

int main() {
    char str[] = "hello rivian world";
    reverse_words(str);
    printf("%s\n", str);
}