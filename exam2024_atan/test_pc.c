// Q6-Q7: check on the PC for x = 0 to 1 with 0.1 steps, against libm atan
#include <stdio.h>
#include <math.h>
#include "fixed.h"
#include "atan_fixed.h"

// the two functions as printed in the official solution, for comparison
static int poly_official(int x)
{ int res = -2;
  res = addfix(res, mulfix(1044, x));
  x = mulfix(x, x); res = addfix(res, mulfix(-197, x));
  x = mulfix(x, x); res = addfix(res, mulfix(-61, x));   // x^4, not x^3
  return res;
}
static int lyons_official(int x)
{ int res = SCALE;
  res = addfix(res, x >> 2); res = addfix(res, x >> 5);  // x instead of x^2
  return divfix(x, res);
}

int main(void)
{ int t, p, l;
  double exact, ep = 0, el = 0, epo = 0, elo = 0;
  printf("   x   poly  lyons  atan(x)   | official: poly  lyons\n");
  for (t = 0; t <= SCALE; t += SCALE / 10)
  { exact = SCALE * atan((double)t / SCALE);
    p = atan_poly(t); l = atan_lyons(t);
    printf("%4d  %5d  %5d  %7.1f   |          %5d  %5d\n", t, p, l, exact,
           poly_official(t), lyons_official(t));
  }
  for (t = 0; t <= SCALE; t++)           // max error over every input
  { exact = SCALE * atan((double)t / SCALE);
    if (fabs(atan_poly(t) - exact) > ep) ep = fabs(atan_poly(t) - exact);
    if (fabs(atan_lyons(t) - exact) > el) el = fabs(atan_lyons(t) - exact);
    if (fabs(poly_official(t) - exact) > epo) epo = fabs(poly_official(t) - exact);
    if (fabs(lyons_official(t) - exact) > elo) elo = fabs(lyons_official(t) - exact);
  }
  printf("max error (x1e-3 rad) for x = 0..1: poly %.1f  lyons %.1f  |  official poly %.1f  lyons %.1f\n",
         ep, el, epo, elo);
  return 0;
}
