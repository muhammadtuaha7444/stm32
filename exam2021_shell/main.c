// Q3, Q5, Q9, Q11: shell trajectory until it falls back on the ground
// The header (float or fixed) is chosen in the Makefile: PROGRAMME = ...
#include HEADER
#ifdef STM32
#include "uart.h"
#else
#include <stdio.h>
#endif

// Q11: acceleration in the barrel read on Fig. 2, one value per ms (x1000 G)
int gun[11] = {1, 4, 8, 14, 14, 12, 9, 7, 6, 5, 4};
#define G      10                         // 1 G = 10 m/s^2
#define COS45  0.70710678                 // cos(45 deg) = sin(45 deg)

#ifdef STM32
static void print_str(const char *s) {while (*s) my_putchar(*s++);}
static void print_val(mytype v)           // v/SCALE with 3 decimals, no printf
{ char buf[24]; int i = 23; unsigned long long a, f;
  if (v < 0) {my_putchar('-'); v = -v;}
  a = (unsigned long long)v / SCALE;
  f = ((unsigned long long)v % SCALE) * 1000 / SCALE;
  buf[i] = 0;
  do {buf[--i] = '0' + a % 10; a /= 10;} while (a);
  print_str(&buf[i]); my_putchar('.');
  my_putchar('0' + f / 100); my_putchar('0' + (f / 10) % 10); my_putchar('0' + f % 10);
}
#ifdef QEMU
static void qemu_exit(void)               // semihosting: stop QEMU at the end
{ register int r0 __asm__("r0") = 0x18, r1 __asm__("r1") = 0x20026;
  __asm__ volatile("bkpt 0xab" : : "r"(r0), "r"(r1));
}
#endif
#else
static void print_str(const char *s) {printf("%s", s);}
static void print_val(mytype v) {printf("%.3f", (double)v / SCALE);}
#endif

static void show(const char *name, mytype v) {print_str(name); print_val(v); print_str("\r\n");}

int main(void)
{ struct shell s;
  mytype dt = (mytype)(0.001 * SCALE);    // 1 ms
  long n = 0;
#ifdef STM32
#ifndef QEMU
  clock_setup();
#endif
  usart_setup();
#endif
  s.ax = 0;                               // Q3: no propulsion along X
  s.ay = (mytype)(-10 * SCALE);           // gravity along Y
  s.x = 0; s.y = 0;
#ifdef ACCEL                              // Q11: start at rest, push by the gun
  s.vx = 0; s.vy = 0;
  for (n = 0; n < 11; n++)
  { s.ax = (mytype)(gun[n] * 1000.0 * G * COS45 * SCALE);
    s.ay = (mytype)((gun[n] * 1000.0 * G * COS45 - 10) * SCALE);
    s = iterate(s, dt);
  }
  s.ax = 0; s.ay = (mytype)(-10 * SCALE); // out of the barrel: gravity only
  show("muzzle vx (m/s)   = ", s.vx);
  show("muzzle vy (m/s)   = ", s.vy);
#else
  s.vx = (mytype)(1000 * COS45 * SCALE);  // 1000 m/s at 45 degrees
  s.vy = (mytype)(1000 * COS45 * SCALE);
#endif
  do {s = iterate(s, dt); n++;}           // Q5: stop when back on the ground
  while (s.y >= 0);

  show("range x (m)       = ", s.x);
  show("height y (m)      = ", s.y);
  show("vx (m/s)          = ", s.vx);
  show("vy (m/s)          = ", s.vy);
  show("flight time (s)   = ", n * dt);
#ifdef STM32
  print_str("done\r\n");
#ifdef QEMU
  qemu_exit();
#endif
  while (1) ;
#endif
  return 0;
}
