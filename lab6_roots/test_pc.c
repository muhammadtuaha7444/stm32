// PC validation of roots.c (gcc -O2 -o test_pc test_pc.c roots.c -lm)
// Checks exactness of the integer roots and the 4-decimal accuracy of
// the fixed point roots against libm (double).
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "roots.h"

#define str(x) #x
#define xstr(x) str(x)   // slide 25: convert N to "N"

static void print_fix(const char *name,double y,int32_t X)
{int32_t a=X<0?-X:X;
 printf("%-6s(%12.4f) = %s%d.%0" xstr(N) "d",name,y,X<0?"-":"",a/SCALE,a%SCALE);
 printf("   libm: %.6f   iterations: %d\n",
        name[0]=='s'?sqrt(y):cbrt(y),root_iter);
}

static uint64_t rnd64(void)
{return(((uint64_t)rand()<<62)^((uint64_t)rand()<<31)^(uint64_t)rand());}

int main()
{uint64_t y,k; uint32_t x; int32_t Y,X; int err=0,maxit=0;
 double e,emax_s=0,emax_c=0;

 // Task 1: integer square root, exhaustive on [0,2^24] + 10^7 random 32 bit
 for (y=0;y<(1UL<<24);y++)
   {x=isqrt32(y); if ((uint64_t)x*x>y || (uint64_t)(x+1)*(x+1)<=y) err++;
    if (root_iter>maxit) maxit=root_iter;}
 for (k=0;k<10000000;k++)
   {y=(uint32_t)rnd64(); x=isqrt32(y);
    if ((uint64_t)x*x>y || (uint64_t)(x+1)*(x+1)<=y) err++;
    if (root_iter>maxit) maxit=root_iter;}
 printf("isqrt32 : %d errors, max %d iterations\n",err,maxit);

 err=0;maxit=0;
 for (k=0;k<10000000;k++)
   {y=rnd64()>>(k%64); x=isqrt64(y);
    if ((unsigned __int128)x*x>y || (unsigned __int128)(x+1)*(x+1)<=y) err++;
    if (root_iter>maxit) maxit=root_iter;
    if (isqrt64_bitwise(y)!=x) err++;}
 printf("isqrt64 : %d errors (and vs bitwise), max %d iterations\n",err,maxit);

 err=0;maxit=0;
 for (k=0;k<10000000;k++)
   {y=rnd64()>>(k%64); x=icbrt64(y);
    if ((unsigned __int128)x*x*x>y || (unsigned __int128)(x+1)*(x+1)*(x+1)<=y) err++;
    if (root_iter>maxit) maxit=root_iter;}
 printf("icbrt64 : %d errors, max %d iterations\n",err,maxit);

 // Tasks 2 and 4: fixed point, compare with libm over the full int32 range
 for (k=0;k<20000000;k++)
   {Y=(int32_t)(rnd64()>>(33+k%31)); if (Y<0) Y=-Y;
    X=sqrt_fix(Y);
    e=fabs((double)X/SCALE-sqrt((double)Y/SCALE)); if (e>emax_s) emax_s=e;
    if (k&1) Y=-Y;
    X=cbrt_fix(Y);
    e=fabs((double)X/SCALE-cbrt((double)Y/SCALE)); if (e>emax_c) emax_c=e;
   }
 printf("sqrt_fix: max error %.6e -> %s (must be < 1e-4)\n",emax_s,emax_s<1./SCALE?"OK":"FAIL");
 printf("cbrt_fix: max error %.6e -> %s (must be < 1e-4)\n\n",emax_c,emax_c<1./SCALE?"OK":"FAIL");

 // examples
 {double t[]={2.,3.,10.,100.,0.5,0.0001,12345.6789,214748.3647};
  int i;
  for (i=0;i<8;i++) print_fix("sqrt",t[i],sqrt_fix((int32_t)llround(t[i]*SCALE)));
  for (i=0;i<8;i++) print_fix("cbrt",t[i],cbrt_fix((int32_t)llround(t[i]*SCALE)));
  print_fix("cbrt",-27.,cbrt_fix(-27*SCALE));
 }
 return(0);
}
