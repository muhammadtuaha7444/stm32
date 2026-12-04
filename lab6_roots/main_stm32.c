// Lab 6 (slide 24) on the STM32F1: integer / fixed point square and cubic
// roots, compared with the floating point libm (newlib) implementation.
//   - real STM32F103 board: 72 MHz, SysTick clocked by the CPU clock
//                           => SysTick ticks = CPU cycles
//   - QEMU stm32vldiscovery (-DQEMU): RCC not emulated so no clock setup;
//     run with "-icount shift=0" (1 instruction = 1 ns) and SysTick at
//     24 MHz => 1 tick = 1000/24 = 41.67 instructions
#include <stdint.h>
#include <math.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/cm3/systick.h>
#include "uart.h"
#include "roots.h"

#define NB 1000                  // number of calls for each timing

volatile int32_t in_fix[8]={2*SCALE,3*SCALE,10*SCALE,100*SCALE,5000,1,
                            123456789,2147483647};
volatile float   in_f[8]  ={2.,3.,10.,100.,0.5,0.0001,12345.6789,214748.3647};
volatile double  in_d[8]  ={2.,3.,10.,100.,0.5,0.0001,12345.6789,214748.3647};
volatile int32_t sink_i;
volatile float   sink_f;
volatile double  sink_d;

/* ------------------------- display (no printf) -------------------- */
static void print_str(const char *s) {while (*s) my_putchar(*s++);}

static void print_uint(uint32_t v)
{char buf[11]; int i=10; buf[i]=0;
 do {buf[--i]='0'+v%10; v/=10;} while (v);
 print_str(&buf[i]);
}

static void print_int(int32_t v)
{if (v<0) {my_putchar('-'); v=-v;}
 print_uint((uint32_t)v);
}

static void print_fix(int32_t X)           // X/SCALE with N=4 decimals
{uint32_t f; int d;
 if (X<0) {my_putchar('-'); X=-X;}
 print_uint(X/SCALE); my_putchar('.');
 f=X%SCALE;
 for (d=SCALE/10;d>0;d/=10) {my_putchar('0'+f/d); f%=d;}  // leading zeros
}

static void pad(int n) {while (n-->0) my_putchar(' ');}
static int ndigits(uint32_t v) {int n=1; while (v>=10) {v/=10;n++;} return n;}

/* ------------------------- timing with SysTick ------------------- */
static void systick_init(void)
{systick_set_clocksource(STK_CSR_CLKSOURCE_AHB);
 systick_set_reload(0x00FFFFFF);
 systick_clear();
 systick_counter_enable();
}
// SysTick counts DOWN on 24 bits
#define ELAPSED(start,stop) (((start)-(stop))&0x00FFFFFF)

#define TIME(expr,result) do{ uint32_t _t0,_t1; int _i;           \
   _t0=systick_get_value();                                         \
   for (_i=0;_i<NB;_i++) {expr;}                                    \
   _t1=systick_get_value();                                         \
   result=ELAPSED(_t0,_t1); } while(0)

static uint32_t ticks_empty;              // loop overhead

static void report(const char *name,uint32_t ticks,int iter)
{uint32_t per_call;
 ticks=(ticks>ticks_empty)?ticks-ticks_empty:0;
#ifdef QEMU
 per_call=(uint32_t)(((uint64_t)ticks*125/3)/NB);   // instructions
#else
 per_call=ticks/NB;                                    // CPU cycles
#endif
 print_str(name);
 pad(8-ndigits(per_call)); print_uint(per_call);
 if (iter>=0) {print_str("   (Newton iter. last call: "); print_int(iter); my_putchar(')');}
 print_str("\r\n");
}

int main(void)
{int i; int32_t r; uint32_t t;
 const char *lbl[8]={"2","3","10","100","0.5","0.0001","12345.6789","214748.3647"};

#ifndef QEMU
 clock_setup();                 // 72 MHz on the STM32F103 board
 init_gpio();
#endif
 usart_setup();
 systick_init();

 print_str("\r\n=== Lab 6: roots with integer / fixed point arithmetic ===\r\n");
#ifdef QEMU
 print_str("target: QEMU stm32vldiscovery, timings in INSTRUCTIONS per call\r\n");
#else
 print_str("target: STM32F103 @ 72 MHz, timings in CPU CYCLES per call\r\n");
#endif

 // Task 1: integer square root
 print_str("\r\n-- 1. integer square root (Newton, floor) --\r\n");
 {uint32_t v[6]={0,15,16,1000000,2000000000,4294967295UL};
  for (i=0;i<6;i++)
    {r=isqrt32(v[i]);
     print_str("isqrt("); print_uint(v[i]); print_str(") = "); print_uint(r);
     print_str("   iterations="); print_int(root_iter); print_str("\r\n");}
 }

 // Task 2: fixed point square root, compared with sqrtf
 print_str("\r\n-- 2. fixed point square root (SCALE=10000) vs libm sqrtf --\r\n");
 for (i=0;i<8;i++)
   {r=sqrt_fix(in_fix[i]);
    print_str("sqrt("); print_str(lbl[i]); print_str(")"); pad(12-(int)__builtin_strlen(lbl[i]));
    print_str("fix="); print_fix(r);
    print_str("  sqrtf="); print_fix((int32_t)(sqrtf(in_f[i])*SCALE));
    print_str("  iter="); print_int(root_iter); print_str("\r\n");}

 // Task 4: cubic root
 print_str("\r\n-- 4. fixed point cubic root vs libm cbrtf --\r\n");
 for (i=0;i<8;i++)
   {r=cbrt_fix(in_fix[i]);
    print_str("cbrt("); print_str(lbl[i]); print_str(")"); pad(12-(int)__builtin_strlen(lbl[i]));
    print_str("fix="); print_fix(r);
    print_str("  cbrtf="); print_fix((int32_t)(cbrtf(in_f[i])*SCALE));
    print_str("  iter="); print_int(root_iter); print_str("\r\n");}
 r=cbrt_fix(-27*SCALE);
 print_str("cbrt(-27)         fix="); print_fix(r); print_str("\r\n");

 // Task 3: execution time
 print_str("\r\n-- 3. execution time, average over ");
 print_uint(NB); print_str(" calls --\r\n");
#ifdef QEMU
 print_str("function                 instr/call\r\n");
#else
 print_str("function                 cycles/call\r\n");
#endif
 TIME(sink_i=in_fix[_i&7],ticks_empty);
 TIME(sink_i=isqrt32((uint32_t)in_fix[_i&7]),t);            report("isqrt32 (int Newton)    ",t,root_iter);
 TIME(sink_i=sqrt_fix(in_fix[_i&7]),t);                      report("sqrt_fix (Newton, 64b)  ",t,root_iter);
 TIME(sink_i=isqrt64_bitwise((uint64_t)in_fix[_i&7]*SCALE),t); report("sqrt_fix (bit by bit)   ",t,-1);
 TIME(sink_f=sqrtf(in_f[_i&7]),t);                           report("sqrtf  (libm float)     ",t,-1);
 TIME(sink_d=sqrt(in_d[_i&7]),t);                            report("sqrt   (libm double)    ",t,-1);
 TIME(sink_i=cbrt_fix(in_fix[_i&7]),t);                      report("cbrt_fix (Newton, 64b)  ",t,root_iter);
 TIME(sink_f=cbrtf(in_f[_i&7]),t);                           report("cbrtf  (libm float)     ",t,-1);
 TIME(sink_d=cbrt(in_d[_i&7]),t);                            report("cbrt   (libm double)    ",t,-1);

 print_str("\r\ndone.\r\n");
 while (1) ;
 return 0;
}
