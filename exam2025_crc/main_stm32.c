// Exam 2025 Q4-Q9: hardware CRC unit of the STM32F1 vs software CRC
//  board : real CRC unit, times in CPU cycles (SysTick = CPU clock)
//  QEMU  : the CRC unit is NOT emulated by QEMU 6.2 (it reads 0),
//          times in instructions (-icount shift=0, 1 tick = 41.67 instr.)
#include <stdint.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/crc.h>          // Q4: libopencm3 supports the F1 CRC unit
#include "uart.h"
#include "crc_soft.h"

#define NB 1000
volatile uint32_t sink;

static void print_str(const char *s) {while (*s) my_putchar(*s++);}
static void print_hex(uint32_t v)
{ int i; print_str("0x");
  for (i = 28; i >= 0; i -= 4) my_putchar("0123456789ABCDEF"[(v >> i) & 0xF]);
}
static void print_uint(unsigned int v)
{ char buf[11]; int i = 10; buf[i] = 0;
  do {buf[--i] = '0' + v % 10; v /= 10;} while (v);
  print_str(&buf[i]);
}

// Q4: CRC of one 32-bit word with the hardware unit
uint32_t crc_hw(uint32_t word)
{ crc_reset();                             // CRC_DR = 0xFFFFFFFF
  __asm__ volatile("nop");                 // the reset needs a cycle (see report)
  return crc_calculate(word);              // write CRC_DR, read the result
}

#ifdef QEMU
static void qemu_exit(void)
{ register int r0 __asm__("r0") = 0x18, r1 __asm__("r1") = 0x20026;
  __asm__ volatile("bkpt 0xab" : : "r"(r0), "r"(r1));
}
#endif

int main(void)
{ uint8_t msg[4] = {0x00, 0x01, 0x02, 0x03};
  uint32_t word = 0x00010203, t0, t1;
  int i;
#ifndef QEMU
  clock_setup();
#endif
  usart_setup();
  rcc_periph_clock_enable(RCC_CRC);        // Q5: never forget the peripheral clock
  systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
  systick_set_reload(0xFFFFFF);
  systick_counter_enable();

  print_str("\r\nCRC of the word 0x00010203:\r\n  hardware: ");
  print_hex(crc_hw(word));
  print_str("\r\n  software: ");
  print_hex(crc32_simple(msg, 4, 0xFFFFFFFF));
  print_str("   (MPEG-2, expected 0x6B6DC92A)\r\n");

  t0 = systick_get_value();
  for (i = 0; i < NB; i++) sink = crc_hw(word + i);
  t1 = systick_get_value();
  print_str("hardware CRC: "); print_uint(((t0 - t1) & 0xFFFFFF)
#ifdef QEMU
                                          * 125 / 3
#endif
                                          / NB);
  print_str("\r\nsoftware CRC: ");
  t0 = systick_get_value();
  for (i = 0; i < NB; i++) {msg[3] = i; sink = crc32_simple(msg, 4, 0xFFFFFFFF);}
  t1 = systick_get_value();
  print_uint(((t0 - t1) & 0xFFFFFF)
#ifdef QEMU
             * 125 / 3
#endif
             / NB);
#ifdef QEMU
  print_str(" instructions per CRC\r\n");
#else
  print_str(" cycles per CRC\r\n");
#endif
  print_str("done\r\n");
#ifdef QEMU
  qemu_exit();
#endif
  while (1) ;
  return 0;
}
