// Lab 6 (slide 24): square root and cubic root using integer arithmetic only.
// Portable C: compiled for the PC (test_pc) and for the STM32 (main_stm32).
#include "roots.h"

volatile int root_iter;

// Number of significant bits of y (y>0). __builtin_clz maps to the CLZ
// instruction of the Cortex-M3.
static int nbits32(uint32_t y) {return 32-__builtin_clz(y);}
static int nbits64(uint64_t y) {return 64-__builtin_clzll(y);}

/* ---------------------------------------------------------------------
 * Task 1: integer square root by Newton's method (slides 10-11)
 *   f(x)=y-x^2, f'(x)=-2x  =>  x(n+1) = x(n)/2 + y/(2 x(n)) = (x(n) + y/x(n))/2
 * Initial guess: x0 = 2^ceil(nbits/2) >= sqrt(y), so the sequence
 * DECREASES monotonically towards floor(sqrt(y)).
 * Completion condition: stop as soon as x(n+1) >= x(n): x(n) is then
 * exactly floor(sqrt(y)) (integer division never lets it go below).
 * ------------------------------------------------------------------- */
uint32_t isqrt32(uint32_t y)
{uint32_t x,xn;
 root_iter=0;
 if (y<2) return(y);
 x=1UL<<((nbits32(y)+1)/2);
 while (1)
   {xn=(x+y/x)>>1;
    root_iter++;
    if (xn>=x) return(x);          // completion condition
    x=xn;
   }
}

uint32_t isqrt64(uint64_t y)
{uint64_t x,xn;
 root_iter=0;
 if (y<2) return((uint32_t)y);
 x=1ULL<<((nbits64(y)+1)/2);
 while (1)
   {xn=(x+y/x)>>1;
    root_iter++;
    if (xn>=x) return((uint32_t)x);
    x=xn;
   }
}

// Bonus: classical digit-by-digit (base 2) square root: only shifts,
// additions and comparisons, no division (useful on CPUs without a
// 64-bit divider: the Cortex-M3 only has a 32-bit hardware divider).
uint32_t isqrt64_bitwise(uint64_t y)
{uint64_t res=0,bit=1ULL<<62;
 root_iter=0;
 while (bit>y) bit>>=2;
 while (bit!=0)
   {root_iter++;
    if (y>=res+bit) {y-=res+bit; res=(res>>1)+bit;}
    else res>>=1;
    bit>>=2;
   }
 return((uint32_t)res);
}

/* ---------------------------------------------------------------------
 * Task 2: fixed point square root, 4 decimals.
 * Input  Y = y*SCALE, output X = sqrt(y)*SCALE.
 * Scaling: sqrt(Y) = sqrt(y)*sqrt(SCALE) is NOT what we want, so the input
 * is scaled ONCE MORE by SCALE before the integer square root:
 *       sqrt(Y*SCALE) = sqrt(y*SCALE^2) = sqrt(y)*SCALE
 * Y*SCALE needs up to 31+14=45 bits -> 64 bit (long long) integers.
 * This is the same as iterating x=(x+divfix(Y,x))/2 since
 * divfix(Y,x)=Y*SCALE/x (slide 8).
 * Result is truncated (floor): error < 1/SCALE = 0.0001.
 * ------------------------------------------------------------------- */
int32_t sqrt_fix(int32_t Y)
{if (Y<0) return(-1);                       // undefined
 return((int32_t)isqrt64((uint64_t)Y*SCALE));
}

/* ---------------------------------------------------------------------
 * Task 4: cubic root, solution of f(x)=y-x^3=0, f'(x)=-3x^2
 *   x(n+1) = x(n) - (x(n)^3-y)/(3x(n)^2) = (2 x(n) + y/x(n)^2) / 3
 * Same strategy: start above the solution (x0=2^ceil(nbits/3)),
 * stop when the sequence stops decreasing -> floor(cbrt(y)).
 * Fixed point: cbrt(Y*SCALE^2) = cbrt(y*SCALE^3) = cbrt(y)*SCALE
 *   -> the input must be scaled by SCALE^2 (|Y|*1e8 fits in 64 bits).
 * ------------------------------------------------------------------- */
uint32_t icbrt64(uint64_t y)
{uint64_t x,xn;
 root_iter=0;
 if (y<2) return((uint32_t)y);
 x=1ULL<<((nbits64(y)+2)/3);
 while (1)
   {xn=(2*x+y/(x*x))/3;
    root_iter++;
    if (xn>=x) return((uint32_t)x);
    x=xn;
   }
}

/* ---------------------------------------------------------------------
 * Conversion between real numbers and fixed point (Y = y*SCALE)
 * ------------------------------------------------------------------- */
int32_t to_fix(double y)                    // real -> fixed point (rounded)
{if (y<0) return((int32_t)(y*SCALE-0.5));
 return((int32_t)(y*SCALE+0.5));
}

double from_fix(int32_t X)                  // fixed point -> real
{return((double)X/SCALE);}

int32_t cbrt_fix(int32_t Y)       // cubic root is defined for negative values
{uint64_t a;
 if (Y<0) {a=(uint64_t)(-(int64_t)Y); return(-(int32_t)icbrt64(a*SCALE*SCALE));}
 a=(uint64_t)Y;
 return((int32_t)icbrt64(a*SCALE*SCALE));
}
