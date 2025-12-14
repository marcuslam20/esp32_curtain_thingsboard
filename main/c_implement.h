// main/c_implement.h
#ifndef C_IMPLEMENT_H
#define C_IMPLEMENT_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define CMT_GPIO_MODE_INPUT     1
#define CMT_GPIO_MODE_OUTPUT_PP 2

typedef uint8_t byte;          // ← QUAN TRỌNG: cho toàn bộ driver cũ dùng "byte"

#define CMT2300A_GetTickCount()    ((uint32_t)millis())

void log_debug(const char *format, ...);

void M_GPIO_Pin_Setting(uint8_t port, uint8_t pin, uint8_t mode);
void GPIO_SetBits(uint8_t port, uint8_t pin);
void GPIO_ResetBits(uint8_t port, uint8_t pin);
uint8_t GPIO_ReadInputDataBit(uint8_t port, uint8_t pin);

void m_system_delay_us(uint32_t us);
void m_system_delay_ms(uint32_t ms);
uint64_t millis(void);

void saveBytesToPrefs(const char* ns, const char* key, const uint8_t* data, size_t len);
bool readBytesFromPrefs(const char* ns, const char* key, uint8_t* buf, size_t len);

void parse_tuya(uint8_t *tuya_mes, int len);
void receive_packet(uint8_t *tuya_mes, int len);
void process_all_packets(void);
uint32_t get_last_receive_time(void);
uint8_t get_packet_count(void);

#endif