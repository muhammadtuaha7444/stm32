// IIR filter in fixed point: reads lfsr.txt, writes iir_filtered.txt
// a[0].y[n] = sum b[k].x[n-k] - sum_{k>=1} a[k].y[n-k]   (a[0] = 1 = 2^SHIFT)
#include <stdio.h>
#include "iir_coefs.h"

int main(void)
{ FILE *in = fopen("lfsr.txt", "r");
  FILE *out = fopen("iir_filtered.txt", "w");
  long long x[NCOEF] = {0};  // last NCOEF inputs,  x[0] = newest   (scale 2^SHIFT)
  long long y[NCOEF] = {0};  // last NCOEF outputs, y[0] = newest   (scale 2^SHIFT)
  long long acc, v;
  int bit, k;

  if (in == NULL) { printf("lfsr.txt not found: run make run\n"); return 1; }
  while (fscanf(in, "%d %*s", &bit) == 1)    // first column = the bit
  { for (k = NCOEF - 1; k > 0; k--) { x[k] = x[k - 1]; y[k] = y[k - 1]; }  // shift old samples
    x[0] = bit ? (1 << SHIFT) : -(1 << SHIFT);          // 0 -> -1, 1 -> +1
    acc = 0;
    for (k = 0; k < NCOEF; k++) acc += b[k] * x[k];     // inputs:       + b[k].x[n-k]
    for (k = 1; k < NCOEF; k++) acc -= a[k] * y[k];     // past outputs: - a[k].y[n-k]
    y[0] = (acc + (1 << (SHIFT - 1))) >> SHIFT;         // / a[0] = 2^SHIFT, rounded
    // print y / 2^SHIFT with 4 decimals, integers only (Lab 6 display)
    v = (y[0] < 0) ? -y[0] : y[0];
    fprintf(out, "%s%lld.%04lld\n", (y[0] < 0) ? "-" : "", v >> SHIFT,
            ((v & ((1 << SHIFT) - 1)) * 10000) >> SHIFT);
  }
  fclose(in); fclose(out);
  printf("iir_filtered.txt written\n");
  return 0;
}
