// Lab 6 (slide 24): square root and cubic root with integers / fixed point
#ifndef ROOTS_H
#define ROOTS_H
#include <stdint.h>

#define SCALE 10000      // fixed point: 4 decimals (value = real * SCALE)
#define N     4          // number of decimals displayed (log10(SCALE))

extern volatile int root_iter;   // number of Newton iterations of the last call

// Task 1: integer square root, Newton x(n+1) = (x(n) + y/x(n)) / 2
uint32_t isqrt32(uint32_t y);
uint32_t isqrt64(uint64_t y);
// bonus: division-free (bit by bit) square root, for speed comparison
uint32_t isqrt64_bitwise(uint64_t y);

// Task 2: fixed point square root, input and output scaled by SCALE
int32_t sqrt_fix(int32_t Y);

// Task 4: integer and fixed point cubic root, x(n+1) = (2 x(n) + y/x(n)^2) / 3
uint32_t icbrt64(uint64_t y);
int32_t cbrt_fix(int32_t Y);

// conversion real <-> fixed point (the scaling by SCALE is done here)
int32_t to_fix(double y);
double  from_fix(int32_t X);

#endif
