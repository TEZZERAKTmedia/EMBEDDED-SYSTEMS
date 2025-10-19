#include <stdio.h>
#include <freertos/FreeRTOs.h>
// ADC analog input setup for assistance
void adc_init() {
    //Set adc resolutution to 12 bits value 0-4095
    adc1_config_channel_atten(ADC_WIDTH_BIT_12);

    //Configure channel 0 (GPIO36) with 11 dB attenuation
    // -> allows ~0-3.3v input range
    adc1_config_channel_atten(ADC_CHANNEL_0, ADC_ATTENDB_11);
}

int read_distance() {
    return adc1_get_raw(ADC_CHANNEL_0);
}

void digital_init(int gpio) {
    //Configure this GPIO as an input pin
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << gpio), //select wich pin
        .mode = GPIO_MODE_INPUT,  //set as input 
        .pull_up_en = GPIO_PULLUP_DISABLE, //disable pull up reisitor
        .pull_down_en = GPIO_PULLDOWN_DISABLE, //disable pull down resistor
        .intr_type = GPIO_INTR_DISABLE // no interrupts
    };
    gpio_config(&io_conf);
}

int read_beacon() { return gpio_get_level(IR_BEACON_GPIO); }
int read_left_ir() { return gpio_get_level(PRECISION_L_GPIO); }
int read_right_ir() { return gpio_get_level(PRECISION_R_GPIO);}

#define SENSOR_SERVICE_UUID "12345678-1234-5678-1234-56789abcdef0"
#define DISTANCE_CHAR_UUID  "12345678-1234-5678-1234-56789abcdef1"
#define BEACON_CHAR_UUID    "12345678-1234-5678-1234-56789abcdef2"
#define LEFT_IR_CHAR_UUID   "12345678-1234-5678-1234-56789abcdef3"
#define RIGHT_IR_CHAR_UUID  "12345678-1234-5678-1234-56789abcdef4"

static uint16_t distance_handle;
static uint16_t beacon_handle;
static uint16_t left_handle;
static uint16_t right_handle;

// define the GATT characteristiects with 4 notify capable characteristics
static const struct ble_gatt_svc_def gatt_svr_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY, //primary service not scondary
        .uuid = BLE_UUID128_DECLARE(SENSOR_SERVICE_UUID), //Service UUID
        .characteristics = (struct ble_gatt_chr_def[]), {// Array of characteristcs
            {
                .uuid = BLE_UUID128_DECLARE(DISTANCE_CHAR_UUID), //define and use the distance sensor UUID
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY // client can read and subscribe
                .val_handle = &distance_handle // store the handle for notifications   
            }, {
                .uuid =
                .flags = 
                .val_handle =  
            }, {
                .uuid = 
                .flags = 
                .val_handle = 
            }, {
                .uuid = 
                .flags = 
                .val_handle = 
            }, {
                0, //End of charracteristic list
            }
        }
    },
    {0} //Endo of service list 
};

// === Helper to send notifications ===
// con_handle = conneciton ID of the Pi.  It this a predefined value on the pi? or is it defined in our BLE peripheral logic?


void notify_value(unit16_t conn_handle, uint16_t cahr_val_handle, int value) {
    //Wrap the int into BLE buffer (os_buf = NimBLE message buffer)
    struct os_mbuf *om = ble_hs_mbuf_from_flat
}


#include <stdio.h>
#include <string.h>


void reverse_range(char *s, int left, int right) {
    while (left < right) {
        tmp = s[left];
        s[left] = s[right];
        s[right] = tmp;
        left++;
        right--;
    }
}

void reverse_word(char *s) {
    int n = strnlen(s);
    reverse_range(s, 0, n-1)
    int start = 0;

    for (int i = 0; i <= n; i++) {
        if (s[i] == '' || s[i] == '\n') {
            reverse_range(s, 0, n-1);
            start = i + 1;
        }
        reverse__range(n + 1);
        
    }
    
}

int main() {
    char tmp[] = "hello rivian world";
    reverse_word(tmp);
    printf("%s\n", tmp);

}