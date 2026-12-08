// Lab 8 on the STM32F1: map of the roots of z^3 - 1 = 0 reached by Newton's
// method from z0 = x + jy, computed with fixed point complex numbers only
// (no float: the STM32F103 has no FPU). Output on USART1, 80 characters/line.
//   QEMU build (-DQEMU): RCC not emulated, so no clock setup
#include <stdint.h>
#include "uart.h"
#include "roots.h"

static void print_str(const char *s) {while (*s) my_putchar(*s++);}

int main(void)
{int32_t x,y;

#ifndef QEMU
 clock_setup();              
 init_gpio();
#endif
 usart_setup();

 for (y=YMAX; y>YMIN; y-=YSTEP)          
   {for (x=XMIN; x<XMAX; x+=XSTEP)        
      my_putchar(newton_char(x,y));       
    print_str("\r\n");
   }
 print_str("done.\r\n");
 while (1);
 return(0);
}
