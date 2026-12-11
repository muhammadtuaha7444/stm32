#include "fixed.h"
#include "atan_fixed.h"

// Q5: octave polyfit(x, atan(x), 3) on [0,1], coefficients x 1000
#define D -61
#define C -197
#define B 1044
#define A -2

// Q3/Q6: Horner A + x(B + x(C + x.D)): 3 multiplications, 3 additions
int atan_poly(int x)
{ int res = D;
  res = addfix(C, mulfix(res, x));        // C + D.x
  res = addfix(B, mulfix(res, x));        // B + x(C + D.x)
  res = addfix(A, mulfix(res, x));        // A + x(B + x(C + D.x))
  return res;
}

// Q4/Q7: 0.28125 = 1/4 + 1/32: two shifts instead of a multiplication
int atan_lyons(int x)
{ int x2 = mulfix(x, x);                  // x^2 (the only multiplication)
  int den = addfix(SCALE, addfix(x2 >> 2, x2 >> 5));   // 1 + x^2/4 + x^2/32
  return divfix(x, den);                  // the only division
}
