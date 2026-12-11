// Exam 2024 Q8-Q12: atan approximations on the STM32F100 (QEMU stm32vldiscovery)
//  - QEMU (-DQEMU, run with -icount shift=0): SysTick at 24 MHz with 1 instruction
//    = 1 ns, so 1 tick = 41.67 instructions -> times printed in INSTRUCTIONS
//  - board: SysTick = CPU clock -> times printed in CYCLES; the GPIOs PC8/PC9
//    also go high during each function for the oscilloscope (Q9, exam method)
//  - make NEWLIB=1 adds newlib's atan() (Q10, Q11)
#include <math.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include "uart.h"
#include "fixed.h"
#include "atan_fixed.h"

#define NB 1000                       // calls per timing
volatile int res;                     // Q8: volatile -> gcc must compute res
volatile float resf;

static void print_str(const char *s) {while (*s) my_putchar(*s++);}
static void print_uint(unsigned int v)
{ char buf[11]; int i = 10; buf[i] = 0;
  do {buf[--i] = '0' + v % 10; v /= 10;} while (v);
  print_str(&buf[i]);
}
static void print_int(int v) {if (v < 0) {my_putchar('-'); v = -v;} print_uint(v);}

static unsigned int ticks(void) {return systick_get_value();}   // counts DOWN
static void report(const char *name, unsigned int t0, unsigned int t1)
{ unsigned int t = (t0 - t1) & 0xFFFFFF;
#ifdef QEMU
  t = (unsigned int)((unsigned long long)t * 125 / 3 / NB);     // instructions
#else
  t = t / NB;                                                     // cycles
#endif
  print_str(name); print_uint(t); print_str("\r\n");
}

#ifdef QEMU
static void qemu_exit(void)
{ register int r0 __asm__("r0") = 0x18, r1 __asm__("r1") = 0x20026;
  __asm__ volatile("bkpt 0xab" : : "r"(r0), "r"(r1));
}
#endif

int main(void)
{ int i, t;
  unsigned int t0, t1;
#ifndef QEMU
  clock_setup();
  rcc_periph_clock_enable(RCC_GPIOC);
  gpio_set_mode(GPIOC, GPIO_MODE_OUTPUT_2_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, GPIO8 | GPIO9);
#endif
  usart_setup();
  systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
  systick_set_reload(0xFFFFFF);
  systick_counter_enable();

  print_str("\r\nx  poly  lyons (x1000)\r\n");
  for (t = 0; t <= SCALE; t += SCALE / 10)
  { print_int(t); my_putchar(' '); print_int(atan_poly(t));
    my_putchar(' '); print_int(atan_lyons(t)); print_str("\r\n");
  }
#ifdef QEMU
  print_str("time per call (instructions):\r\n");
#else
  print_str("time per call (CPU cycles):\r\n");
#endif
  t0 = ticks(); for (i = 0; i < NB; i++) res = i;                      t1 = ticks(); report("  empty loop  ", t0, t1);
  gpio_set(GPIOC, GPIO9);
  t0 = ticks(); for (i = 0; i < NB; i++) res = atan_poly(i);          t1 = ticks(); report("  atan_poly   ", t0, t1);
  gpio_clear(GPIOC, GPIO9); gpio_set(GPIOC, GPIO8);
  t0 = ticks(); for (i = 0; i < NB; i++) res = atan_lyons(i);         t1 = ticks(); report("  atan_lyons  ", t0, t1);
  gpio_clear(GPIOC, GPIO8);
#ifdef NEWLIB
  t0 = ticks(); for (i = 0; i < NB; i++) resf = atan((float)i / SCALE); t1 = ticks(); report("  newlib atan ", t0, t1);
#endif
  print_str("done\r\n");
#ifdef QEMU
  qemu_exit();
#endif
  while (1) ;
  return 0;
}
