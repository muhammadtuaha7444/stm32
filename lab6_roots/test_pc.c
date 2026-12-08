// Lab 6 - simple PC test of roots.c, compared with libm (math.h)
// gcc -O2 -Wall -o test_pc test_pc.c roots.c -lm ; ./test_pc
#include <stdio.h>
#include <math.h>
#include "roots.h"

int main()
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
 printf("  check y = -999.9999 .. 999.9999: %d results with error >= 0.0001\n",errors);
 return(0);
}
