// Task 3 (code size): minimal programs computing ONE root, without UART,
// so that "arm-none-eabi-size" only measures the root implementation.
//   -DVARIANT=0  nothing (reference: empty program)
//   -DVARIANT=1  sqrt_fix  (fixed point Newton)
//   -DVARIANT=2  sqrtf     (libm, float)
//   -DVARIANT=3  sqrt      (libm, double)
//   -DVARIANT=4  cbrt_fix  (fixed point Newton)
//   -DVARIANT=5  cbrtf     (libm, float)
//   -DVARIANT=6  cbrt      (libm, double)
#include <math.h>
#include <stdint.h>
#include "roots.h"

volatile int32_t in_i=2*SCALE, out_i;
volatile float   in_f=2.f,     out_f;
volatile double  in_d=2.,      out_d;

int main(void)
{
#if   VARIANT==1
 out_i=sqrt_fix(in_i);
#elif VARIANT==2
 out_f=sqrtf(in_f);
#elif VARIANT==3
 out_d=sqrt(in_d);
#elif VARIANT==4
 out_i=cbrt_fix(in_i);
#elif VARIANT==5
 out_f=cbrtf(in_f);
#elif VARIANT==6
 out_d=cbrt(in_d);
#endif
 while (1) ;
 return 0;
}
