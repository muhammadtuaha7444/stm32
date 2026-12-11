#include "ad7293.h"

// Q2: sum of 10 words of 12 bits: 0 .. 10 x 4095 = 40950 > 32767 (short)
// but < 65535: an unsigned short is enough
unsigned short adc_sum10(unsigned short w[10])
{ unsigned short sum = 0;
  int k;
  for (k = 0; k < 10; k++) sum += w[k];
  return sum;
}

// Q3: average V = (sum/10) x 1.25/4096, so 10.V = sum x 1.25/4096 = 5.sum/2^14
// 5 x 40950 = 204750 needs 32 bits for the intermediate product
unsigned short volts_x10(unsigned short sum)
{ return (unsigned short)((5UL * sum) >> 14);
}

// Q3: 1000.V = (sum/10) x 1250/4096 = 125.sum/2^12 (125 x 40950 fits in 32 bits)
unsigned short millivolts(unsigned short sum)
{ return (unsigned short)((125UL * sum) >> 12);
}

// Q4: 0.125 degree/LSB: multiply by 0.125 = divide by 8 = shift by 3
// (signed word and arithmetic shift, so negative temperatures stay negative)
short temperature(short w)
{ return w >> 3;
}

// Q5: the 12 DAC bits are the 12 MSBs of the 16-bit register, 4 LSBs unused
unsigned short dac_register(unsigned short s)
{ return (unsigned short)(s << 4);
}

// Q8: test bit 3 of the 16-bit register 0x15 (value read on the SPI bus)
void check_isense3_low(unsigned short reg15, void (*action1)(void), void (*action2)(void))
{ if (((reg15 >> 3) & 1) != 0) action1();
  else action2();
}
