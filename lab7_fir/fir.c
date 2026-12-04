// FIR filter in fixed point: reads lfsr.txt, writes filtered.txt
#include <stdio.h>
#include "fir_coefs.h"

int main(void)
{ FILE *in = fopen("lfsr.txt", "r");
  FILE *out = fopen("filtered.txt", "w");
  int x[NTAPS] = {0};        // last NTAPS input samples, x[0] = newest
  int bit, k;
  long y, a;

  if (in == NULL) { printf("lfsr.txt not found: run ./lfsr > lfsr.txt\n"); return 1; }
  while (fscanf(in, "%d %*s", &bit) == 1)    // first column = the bit
  { for (k = NTAPS - 1; k > 0; k--) x[k] = x[k - 1];   // shift old samples
    x[0] = bit ? 1 : -1;                     // 0 -> -1, 1 -> +1
    y = 0;
    for (k = 0; k < NTAPS; k++) y += (long)b[k] * x[k];  // y = sum b[k].x[n-k]
    // print y / 2^SHIFT with 4 decimals, integers only (Lab 6 display)
    a = (y < 0) ? -y : y;
    fprintf(out, "%s%ld.%04ld\n", (y < 0) ? "-" : "", a >> SHIFT,
            ((a & ((1L << SHIFT) - 1)) * 10000) >> SHIFT);
  }
  fclose(in); fclose(out);
  printf("filtered.txt written\n");
  return 0;
}
