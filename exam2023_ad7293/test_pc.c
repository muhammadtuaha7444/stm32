// PC check of the AD7293 integer formulas against floating point
#include <stdio.h>
#include "ad7293.h"

static int called;
static void action1(void) {called = 1;}
static void action2(void) {called = 2;}

int main(void)
{ unsigned short w[10], sum;
  long s; int k, err10 = 0, errmv = 0;
  double v, worst10 = 0, worstmv = 0;

  for (k = 0; k < 10; k++) w[k] = 4095;               // Q2: worst case
  sum = adc_sum10(w);
  printf("Q2: sum of 10 x 4095 = %u (fits an unsigned short, max 65535)\n", sum);

  for (s = 0; s <= 40950; s++)                        // Q3: every possible sum
  { v = s / 10.0 * 1.25 / 4096;                       // exact average voltage
    if (v * 10 - volts_x10(s) > worst10) worst10 = v * 10 - volts_x10(s);
    if (v * 1000 - millivolts(s) > worstmv) worstmv = v * 1000 - millivolts(s);
    if (v * 10 - volts_x10(s) < 0 || v * 10 - volts_x10(s) >= 1) err10++;
    if (v * 1000 - millivolts(s) < 0 || v * 1000 - millivolts(s) >= 1) errmv++;
  }
  printf("Q3: 0.1 V display: %d errors, worst truncation %.4f digit (< 1)\n", err10, worst10);
  printf("Q3: 1 mV display : %d errors, worst truncation %.4f digit (< 1)\n", errmv, worstmv);
  printf("    full scale 40950 -> %u.%u V and %u mV\n",
         volts_x10(40950) / 10, volts_x10(40950) % 10, millivolts(40950));
  printf("    (the official w/4096 would give %u -> %u.%u V: 25%% too low)\n",
         40950 / 4096, (40950 / 4096) / 10, (40950 / 4096) % 10);

  printf("Q4: w=200 -> %d C, w=-80 -> %d C\n", temperature(200), temperature(-80));
  printf("Q5: s=0xABC -> register 0x30 = 0x%04X\n", dac_register(0xABC));
  check_isense3_low(0x0008, action1, action2); printf("Q8: reg=0x0008 -> action%d\n", called);
  check_isense3_low(0x0007, action1, action2); printf("Q8: reg=0x0007 -> action%d\n", called);
  return 0;
}
