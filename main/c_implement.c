// main/c_implement.c  ← DÁN ĐÈ TOÀN BỘ NỘI DUNG NÀY
#include "c_implement.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <driver/gpio.h>
#include <esp_timer.h>
#include <esp_rom_sys.h>     // thay cho ets_delay_us
#include <esp_log.h>
#include <nvs.h>

static const char* TAG = "CMT2300A";

// ====================================================================
// 1. Log
// ====================================================================
void log_debug(const char* format, ...) {
    char buf[256];
    va_list args;
    va_start(args, format);
    vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);
    ESP_LOGI(TAG, "%s", buf);
}

// ====================================================================
// 2. GPIO & Delay
// ====================================================================
void M_GPIO_Pin_Setting(uint8_t port, uint8_t pin, uint8_t mode) {
    gpio_num_t g = (gpio_num_t)pin;
    if (mode == CMT_GPIO_MODE_INPUT) {
        gpio_set_direction(g, GPIO_MODE_INPUT);
        gpio_set_pull_mode(g, GPIO_PULLDOWN_ONLY);
    } else {
        gpio_set_direction(g, GPIO_MODE_OUTPUT);
    }
}

void GPIO_SetBits(uint8_t port, uint8_t pin)   { gpio_set_level((gpio_num_t)pin, 1); }
void GPIO_ResetBits(uint8_t port, uint8_t pin) { gpio_set_level((gpio_num_t)pin, 0); }
uint8_t GPIO_ReadInputDataBit(uint8_t port, uint8_t pin) {
    return gpio_get_level((gpio_num_t)pin);
}

void m_system_delay_us(uint32_t us) { esp_rom_delay_us(us); }
void m_system_delay_ms(uint32_t ms) { vTaskDelay(pdMS_TO_TICKS(ms)); }

uint64_t millis(void) {
    return esp_timer_get_time() / 1000ULL;
}

// ====================================================================
// 3. NVS thay Preferences
// ====================================================================
void saveBytesToPrefs(const char* ns, const char* key, const uint8_t* data, size_t len) {
    nvs_handle_t h;
    if (nvs_open(ns, NVS_READWRITE, &h) != ESP_OK) {
        ESP_LOGE(TAG, "NVS open failed: %s", ns);
        return;
    }
    nvs_set_blob(h, key, data, len);
    nvs_commit(h);
    nvs_close(h);
}

bool readBytesFromPrefs(const char* ns, const char* key, uint8_t* buf, size_t len) {
    nvs_handle_t h;
    size_t l = len;
    if (nvs_open(ns, NVS_READONLY, &h) != ESP_OK) return false;
    esp_err_t err = nvs_get_blob(h, key, buf, &l);
    nvs_close(h);
    return (err == ESP_OK && l == len);
}

// ====================================================================
// 4. Xử lý packet Tuya (dùng uint8_t thay byte, ESP_LOG thay Serial)
// ====================================================================
#define MAX_PACKETS     10
#define MAX_PACKET_LEN  256

static uint8_t packet_buffer[MAX_PACKETS][MAX_PACKET_LEN];
static uint16_t packet_lengths[MAX_PACKETS];
static uint8_t packet_count = 0;
static uint32_t last_receive_time = 0;

// extern void send_to_thingsboard(uint8_t id, uint32_t val);      // bạn phải định nghĩa ở file khác
// extern void send_to_thingsboard(uint8_t id, const char* str);

// void parse_tuya(uint8_t *tuya_mes, int len) {
//     int i = 0;
//     while (i < len) {
//         uint8_t id   = tuya_mes[i++];
//         uint8_t type = tuya_mes[i++];
//         uint16_t l   = (tuya_mes[i] << 8) | tuya_mes[i+1]; i += 2;

//         ESP_LOGI(TAG, "DP:%d Type:%d Len:%d", id, type, l);

//         if (type == 1 && l <= 32) {  // raw hoặc string
//             char s[64] = {0};
//             for (int j = 0; j < l && j < 32; j++) {
//                 snprintf(s + strlen(s), sizeof(s) - strlen(s), "%02X ", tuya_mes[i+j]);
//             }
//             send_to_thingsboard(id, s);
//         }
//         else if ((type == 2 || type == 4) && l == 4) {  // value / enum
//             uint32_t val = (tuya_mes[i] << 24) | (tuya_mes[i+1] << 16) |
//                            (tuya_mes[i+2] << 8)  | tuya_mes[i+3];
//             send_to_thingsboard(id, val);
//         }
//         i += l;
//     }
// }

void receive_packet(uint8_t* tuya_mes, int len) {
    if (packet_count >= MAX_PACKETS || len > MAX_PACKET_LEN) {
        ESP_LOGE(TAG, "Buffer đầy hoặc gói quá dài");
        return;
    }
    memcpy(packet_buffer[packet_count], tuya_mes, len);
    packet_lengths[packet_count] = len;
    packet_count++;
    last_receive_time = millis();
    ESP_LOGI(TAG, "Nhận packet #%d len=%d", packet_count, len);
}

void process_all_packets(void) {
    for (int i = 0; i < packet_count; i++) {
        parse_tuya(packet_buffer[i], packet_lengths[i]);
    }
    packet_count = 0;
}

uint32_t get_last_receive_time(void) { return last_receive_time; }
uint8_t get_packet_count(void)       { return packet_count; }