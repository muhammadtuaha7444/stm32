#include <stdint.h>
uint32_t crc32_simple(const uint8_t *bytes, int len, uint32_t init);   // Q8: MSB first
uint32_t crc32_reflected(const uint8_t *bytes, int len);              // standard "CRC-32"
uint32_t crc32_stm32_model(uint32_t word);                             // what the STM32 CRC unit computes
