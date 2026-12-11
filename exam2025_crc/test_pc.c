// Q6-Q8 on the PC: compare with the crccalc.com tables (check = CRC of "123456789")
#include <stdio.h>
#include "crc_soft.h"

static void line(const char *name, uint32_t got, uint32_t expect)
{ printf("%-34s 0x%08X  expected 0x%08X  %s\n", name, got, expect, got == expect ? "OK" : "WRONG");
}

int main(void)
{ const uint8_t check[9] = {'1','2','3','4','5','6','7','8','9'};
  const uint8_t msg[4] = {0x00, 0x01, 0x02, 0x03};
  uint32_t c;

  printf("Check input \"123456789\" (crccalc catalogue values):\n");
  c = crc32_simple(check, 9, 0x00000000); line("CRC-32/CKSUM  init 0, xorout 1s", c ^ 0xFFFFFFFF, 0x765E7680);
  c = crc32_simple(check, 9, 0xFFFFFFFF); line("CRC-32/MPEG-2 init 1s",           c,              0x0376E6E7);
                                          line("CRC-32/BZIP2  init 1s, xorout 1s", c ^ 0xFFFFFFFF, 0xFC891918);
  c = crc32_reflected(check, 9);          line("CRC-32 (reflected, zip)",         c,              0xCBF43926);

  printf("\nMessage bytes 00 01 02 03:\n");
  c = crc32_simple(msg, 4, 0xFFFFFFFF);
  printf("  MPEG-2 0x%08X   BZIP2 0x%08X   CKSUM 0x%08X   CRC-32 0x%08X\n",
         c, c ^ 0xFFFFFFFF, crc32_simple(msg, 4, 0) ^ 0xFFFFFFFF, crc32_reflected(msg, 4));
  printf("\nSTM32 CRC unit (model), one word written in CRC_DR:\n");
  printf("  CRC_DR = 0x00010203 -> 0x%08X  (= MPEG-2 of bytes 00 01 02 03)\n", crc32_stm32_model(0x00010203));
  printf("  *(uint32_t *)msg = 0x%08X (little endian) -> 0x%08X  (= MPEG-2 of 03 02 01 00)\n",
         *(const uint32_t *)msg, crc32_stm32_model(*(const uint32_t *)msg));
  {const uint8_t m2[4] = {0x01, 0x02, 0x03, 0x04};        // message of the official solution
   c = crc32_simple(m2, 4, 0xFFFFFFFF);
   printf("\nOfficial solution bytes 01 02 03 04: BZIP2 0x%08X (official: 0x86C8C832)\n", c ^ 0xFFFFFFFF);}
  return 0;
}
