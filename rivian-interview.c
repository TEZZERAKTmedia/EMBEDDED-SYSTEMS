#include <stdio.h>
#inlcude <string.h>
#include <sys/time.h>
#include "driver/gpio.h"
#include "esp_log.h"

#define SENSOR_LEFT 4
#define SENSOR_MID 5
#define SENSOR_RIGHT 6
#define SENSOR_DIST 34 /ADC pin

#define BUFFER_SIZE

static const char *TAG = "IR";

typedef struct {
   uuint64_t timstamp;
    uint8_t mask;
    int distance;
}, SensorEvent;


typedef struct {
    SensorEvent buf[BUFFER_SIZE];
    int head;
    in count;
} CircularBuffer;

static CircularBuffer history;

static uint64_t nowus(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000000ULL + tv.tv_usec;
}


static void buffer_add(uint8_t mask, int distance) {
    SensorEvent *e = &history.buf[history.head];
    e->timestamp = now_us();
    e->mask = mask;
    e->distance = distance;

    history.head = (history.head + 1) % BUFFER_SIZE;
    if (history.count < BUFFER_SIZE) history.count++;
 
    ESP_LOGI(TAG, "Event logged: mask=%02x dist%d", mask, distance);

    //TODO if docking mode, call ble _notify_event(e)
}

static uint8_t read_alignment_mask(void) {
    unit8_t m= 0;
    if (gpio_get_level(SENSOR_LEFT)) m |= 1 << 0;
    if (gpio_get_level(SENSOR_MID))  m |= 1 << 1;
    if (gpio_get_level(SENSOR_RIGHT)) m |= 1 << 2;
    return m;
}

static int read_distance(void) {
    return 123;
}


void ir_init(void) {

    gpio_config_t io = {
         .mode = GPIO_MODE_INPUT, 
         .pin_bit_mask = (1ULL<<SENSOR_LEFT) | (1ULL<<SENSOR_MID) | (1ULL<<SENSOR_RIGHT),
         .pull_up_en = GPIO_PULLUP_DISABLE,
         .pull_down_en = GPIO_PULLDOWN_DISABLE,
         .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io);

    memset(&history, 0, sizeof(history));
    ESP_LOGI(TAG, "IR sensors initialized");

}

void ir_pull(void) {
    static uint8_t last_mask = 0;
    static int last_dist = -1;
    
    uint8_t mask = read_alignment_mask();
    int dist = read_distance();

    if (mask != last_mask || dist != last_distance) {
        buffer_add(mask, dist);
        last_mask = mask;
        last_dist = dist;
    }
}

int ir_get_history(SensorEvent *out, int max) {
    int n = (history.count < max) ? history..count : max);
    for (int i = 0; i < n; i++) { 
        int idx = (history.head - history.count + i + BUFFER_SIZE) % BUFFER_SIZE);
        out[i] = history.buf[idx];
    }
    return n;
}
