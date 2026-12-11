// Software CRC-32 (sunshine2k "understanding CRC", section 6), polynomial 0x04C11DB7
#include "crc_soft.h"

#define POLY 0x04C11DB7u                    // leading 1 (x^32) implicit

uint32_t crc32_simple(const uint8_t *bytes, int len, uint32_t init)
{ uint32_t crc = init;
  int i, k;
  for (k = 0; k < len; k++)
  { crc ^= (uint32_t)bytes[k] << 24;      // next byte into the MSB side
    for (i = 0; i < 8; i++)
      if (crc & 0x80000000u) crc = (crc << 1) ^ POLY;   // MSB = 1: shift and XOR
      else crc <<= 1;
  }
  return crc;
}

// "CRC-32" of crccalc (zip, Ethernet): same polynomial but bits reflected,
// i.e. bytes processed LSB first: reversed polynomial 0xEDB88320
uint32_t crc32_reflected(const uint8_t *bytes, int len)
{ uint32_t crc = 0xFFFFFFFFu;
  int i, k;
  for (k = 0; k < len; k++)
  { crc ^= bytes[k];
    for (i = 0; i < 8; i++)
      if (crc & 1) crc = (crc >> 1) ^ 0xEDB88320u;
      else crc >>= 1;
  }
  return crc ^ 0xFFFFFFFFu;
}

// STM32F1 CRC unit: reset -> 0xFFFFFFFF, then the 32-bit word written in CRC_DR
// is processed from bit 31 down to bit 0, no reflection, no final XOR
uint32_t crc32_stm32_model(uint32_t word)
{ uint8_t b[4] = {word >> 24, word >> 16, word >> 8, word};   // MSB first
  return crc32_simple(b, 4, 0xFFFFFFFFu);
}
