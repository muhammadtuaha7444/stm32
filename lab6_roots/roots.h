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

// Lab 8: complex numbers in fixed point (both parts = real value * SCALE)
typedef struct
{int32_t re;
 int32_t im;
} complex_t;

complex_t complex_to_fix(double re, double im);   // real -> fixed point (border IN)
complex_t complex_add(complex_t a, complex_t b);
complex_t complex_sub(complex_t a, complex_t b);
complex_t complex_mul(complex_t a, complex_t b);
complex_t complex_div(complex_t a, complex_t b);  // returns 0 if b=0

// Lab 8: Newton's method for z^3 = 1, z(n+1) = (2 z^3 + 1) / (3 z^2)
#define MAXITER 70            // maximum number of Newton iterations
#define EPS     100           // convergence: |z - root| < 0.01  (0.01*SCALE)
#define LIMIT   (10*SCALE)    // |re| or |im| > 10: complex_div would overflow int64 -> z=2z/3

// map of the complex plane (fixed point: value*SCALE)
#define XMIN   (-15000)       // x from -1.5 ...
#define XMAX     15000        // ... to 1.5
#define XSTEP      375        // step 0.0375 = 3/80 -> 80 characters per line
#define YMAX     20000        // y from 2.0 (top of the screen) ...
#define YMIN   (-20000)       // ... down to -2.0
#define YSTEP      750        // step 0.075 (2 x XSTEP: a character is twice as high as wide)

int  newton_z3(complex_t z);              // root reached: 0, 1, 2 or -1 (none)
char newton_char(int32_t x, int32_t y);   // '0', '1', '2' or '!'

#endif
