#include <stdio.h> // http://en.wikipedia.org/wiki/Linear_feedback_shift_register
#include <stdint.h>



int main(void)
{ uint16_t start_state = 0xACE1u; /* Any nonzero start state will work. */
  uint16_t lfsr = start_state;
  unsigned short bit, period = 0;
  int i;
  do
  { /* taps: 16 14 13 11; feedback polynomial: x^16 + x^14 + x^13 + x^11 + 1 */
    bit = ((lfsr >> 0) ^ (lfsr >> 2) ^ (lfsr >> 3) ^ (lfsr >> 5) ) & 1;
    lfsr = (lfsr >> 1) | (bit << 15);
    ++period; printf("%d ", bit);
    for (i = 15; i >= 0; i--) printf("%d", (lfsr >> i) & 1);  // register in binary
    printf("\n");
  } while (period < (1 << 16) - 1);
  return 0;
}
