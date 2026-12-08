// Lab 6 + Lab 8 - simple PC test of roots.c, compared with libm (math.h, complex.h)
// gcc -O2 -Wall -o test_pc test_pc.c roots.c -lm
//   ./test_pc                      -> all tests, with example complex numbers
//   ./test_pc a_re a_im b_re b_im  -> same, complex test with YOUR numbers a and b
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include "roots.h"

// print one result: fixed point (converted back with from_fix) and exact (complex.h)
void print_complex(const char *name, complex_t z, double complex exact)
{printf("  %s = %9.4f %+9.4f j    exact: %9.4f %+9.4f j\n",
        name,from_fix(z.re),from_fix(z.im),creal(exact),cimag(exact));
}

// Lab 8: arithmetic on two complex numbers a and b
void test_complex(double a_re, double a_im, double b_re, double b_im)
{complex_t a=complex_to_fix(a_re,a_im);           // border IN: real -> fixed point
 complex_t b=complex_to_fix(b_re,b_im);
 double complex A=a_re+a_im*I, B=b_re+b_im*I;     // reference in double (PC only)
 printf("  a = %.4f %+.4f j  (stored {%d, %d})\n",a_re,a_im,a.re,a.im);
 printf("  b = %.4f %+.4f j  (stored {%d, %d})\n",b_re,b_im,b.re,b.im);
 print_complex("a + b",complex_add(a,b),A+B);
 print_complex("a - b",complex_sub(a,b),A-B);
 print_complex("a * b",complex_mul(a,b),A*B);
 if (b.re==0 && b.im==0) printf("  a / b = undefined (b = 0)\n");
 else print_complex("a / b",complex_div(a,b),A/B);
 printf("\n");
}

// Lab 8 reference: the same Newton method in double precision (PC only)
char newton_char_double(double x, double y)
{double complex z=x+y*I, roots[3]={1, -0.5+sqrt(3)/2*I, -0.5-sqrt(3)/2*I};
 int n,k;
 for (n=0;n<MAXITER;n++)
   {for (k=0;k<3;k++) if (cabs(z-roots[k])<0.01) return('0'+k);
    if (z==0) return('!');
    z=(2*z*z*z+1)/(3*z*z);
   }
 return('!');
}

int main(int argc, char **argv)
{uint32_t y,x;
 int32_t Y,X;
 int i,errors;
 double values[]={2., 3., 10., 100., 0.5, 0.0001, 12345.6789, -27.};

 // Task 1: integer square root -> result x must be floor(sqrt(y))
 printf("Task 1: integer square root\n");
 for (y=0;y<=100;y+=10)
   {x=isqrt32(y);
    printf("  isqrt(%3u) = %2u   libm: %f   iterations: %d\n",y,x,sqrt(y),root_iter);
   }
 errors=0;
 for (y=0;y<1000000;y++)
   {x=isqrt32(y);
    if (x*x>y || (x+1)*(x+1)<=y) errors++;   // x*x <= y < (x+1)*(x+1)
   }
 printf("  check y = 0 .. 999999: %d errors\n\n",errors);

 // Task 2: fixed point square root, 4 decimals
 printf("Task 2: fixed point square root\n");
 for (i=0;i<7;i++)                          // positive values only
   {X=sqrt_fix(to_fix(values[i]));
    printf("  sqrt(%.4f) = %.4f   libm: %f   iterations: %d\n",
           values[i],from_fix(X),sqrt(values[i]),root_iter);
   }
 errors=0;
 for (Y=0;Y<to_fix(1000.);Y++)              // every fixed point value 0 .. 999.9999
   if (fabs(from_fix(sqrt_fix(Y))-sqrt(from_fix(Y)))>=0.0001) errors++;
 printf("  check y = 0 .. 999.9999: %d results with error >= 0.0001\n\n",errors);

 // Task 4: fixed point cubic root, 4 decimals
 printf("Task 4: fixed point cubic root\n");
 for (i=0;i<8;i++)
   {X=cbrt_fix(to_fix(values[i]));
    printf("  cbrt(%.4f) = %.4f   libm: %f   iterations: %d\n",
           values[i],from_fix(X),cbrt(values[i]),root_iter);
   }
 errors=0;
 for (Y=to_fix(-1000.)+1;Y<to_fix(1000.);Y++)  // -999.9999 .. 999.9999
   if (fabs(from_fix(cbrt_fix(Y))-cbrt(from_fix(Y)))>=0.0001) errors++;
 printf("  check y = -999.9999 .. 999.9999: %d results with error >= 0.0001\n\n",errors);

 // Lab 8: complex numbers in fixed point
 printf("Lab 8: complex arithmetic in fixed point\n");
 if (argc==5)                                     // numbers given by the user
   test_complex(atof(argv[1]),atof(argv[2]),atof(argv[3]),atof(argv[4]));
 else                                             // examples
   {test_complex(1, 1, 2, -0.5);
    test_complex(-3, 4, 0, 6);                    // 1st Newton step from z0=1+j: (2z^3+1)/(3z^2)
    test_complex(0.5, -1.2, 0, 0);                // division by 0
   }

 // Lab 8: one Newton run, then the map of the roots
 {complex_t z0=complex_to_fix(1,1);
  printf("Newton from z0 = 1+1j: root %d after %d iterations\n\n",newton_z3(z0),root_iter);
 }
 printf("Map of the root reached from z0 = x + jy, x in [-1.5:1.5], y in [2:-2]\n");
 printf("0 = 1   1 = -1/2+j0.866   2 = -1/2-j0.866   ! = no root\n");
 {int32_t x,y; char c; int pixels=0;
  errors=0;
  for (y=YMAX; y>YMIN; y-=YSTEP)          // one line of the screen for each y (top to bottom)
    {for (x=XMIN; x<XMAX; x+=XSTEP)       // one character for each x (left to right)
       {c=newton_char(x,y);               // which root is reached from z0 = x + jy ?
        putchar(c);
        if (c!=newton_char_double(from_fix(x),from_fix(y))) errors++;
        pixels++;
       }
     putchar('\n');
    }
  printf("pixels different from the double precision map: %d / %d\n",errors,pixels);
 }
 return(0);
}
