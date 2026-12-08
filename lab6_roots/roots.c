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


/* ---------------------------------------------------------------------
 * Lab 8: complex numbers in fixed point
 * z = re + j*im, both parts stored as (real value * SCALE), like Lab 6.
 * Rules (golden rule: every result must carry SCALE exactly once):
 *   add/sub : S + S = S        -> no correction
 *   mul     : S * S = S^2      -> divide by SCALE
 *   div     : S^2 / S^2 = 1    -> multiply the numerator by SCALE
 * Products use 64 bit integers (like mulfix/divfix) to avoid overflow.
 * ------------------------------------------------------------------- */

// border IN: real parts (double) -> fixed point complex (PC only, uses double)
complex_t complex_to_fix(double re, double im)
{complex_t r;
 r.re=to_fix(re);
 r.im=to_fix(im);
 return(r);
}

complex_t complex_add(complex_t a, complex_t b)     // (a+c) + j(b+d)
{complex_t r;
 r.re=a.re+b.re;
 r.im=a.im+b.im;
 return(r);
}

complex_t complex_sub(complex_t a, complex_t b)     // (a-c) + j(b-d)
{complex_t r;
 r.re=a.re-b.re;
 r.im=a.im-b.im;
 return(r);
}

complex_t complex_mul(complex_t a, complex_t b)     // (ac-bd) + j(ad+bc)
{complex_t r;
 r.re=((int64_t)a.re*b.re-(int64_t)a.im*b.im)/SCALE;
 r.im=((int64_t)a.re*b.im+(int64_t)a.im*b.re)/SCALE;
 return(r);
}

// a/b = a*conj(b)/|b|^2 = [(ac+bd) + j(bc-ad)] / (c^2+d^2)
complex_t complex_div(complex_t a, complex_t b)
{complex_t r={0,0};
 int64_t den=(int64_t)b.re*b.re+(int64_t)b.im*b.im;   // |b|^2, scaled by SCALE^2
 if (den==0) return(r);                               // b=0: undefined, caller must check
 r.re=((int64_t)a.re*b.re+(int64_t)a.im*b.im)*SCALE/den;
 r.im=((int64_t)a.im*b.re-(int64_t)a.re*b.im)*SCALE/den;
 return(r);
}

/* ---------------------------------------------------------------------
 * Lab 8: Newton's method for z^3 - 1 = 0 in the complex plane
 *   z(n+1) = z(n) - f(z)/f'(z) = (2 z^3 + 1) / (3 z^2)
 * Returns which root is reached: 0 -> 1, 1 -> -1/2 + j sqrt(3)/2,
 * 2 -> -1/2 - j sqrt(3)/2, or -1 if no root is reached.
 * ------------------------------------------------------------------- */
static const complex_t roots3[3]={{SCALE,0},{-5000,8660},{-5000,-8660}};

int newton_z3(complex_t z)
{complex_t z2,z3,num,den;
 int64_t dx,dy;
 int k;
 for (root_iter=0;root_iter<MAXITER;root_iter++)
   {// convergence criterion: |z-root|^2 < EPS^2 (squared: no square root needed)
    for (k=0;k<3;k++)
      {dx=z.re-roots3[k].re;
       dy=z.im-roots3[k].im;
       if (dx*dx+dy*dy<(int64_t)EPS*EPS) return(k);
      }

    z2=complex_mul(z,z);                          // z^2
    if (z2.re==0 && z2.im==0) return(-1);         // f'(z)=0: no Newton step
    z3=complex_mul(z2,z);                         // z^3
    num.re=2*z3.re+SCALE; num.im=2*z3.im;         // 2 z^3 + 1   (1 = SCALE)
    den.re=3*z2.re;       den.im=3*z2.im;         // 3 z^2
    z=complex_div(num,den);
   }
 return(-1);                                      // not converged in MAXITER steps
}

// character of the map for the starting point z0 = x + j y (fixed point)
char newton_char(int32_t x, int32_t y)
{complex_t z0={x,y};
 int k=newton_z3(z0);
 if (k<0) return('!');
 return('0'+k);
}
