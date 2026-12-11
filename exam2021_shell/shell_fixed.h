// Q6: shell state with fixed point numbers: value = integer / SCALE
#ifdef DRAG                  // Q12: K.vx^2 needs more decimals (see report)
#define mytype long long
#define SCALE  1000000LL     // 6 decimals, 64-bit integers
#else
#define mytype long
#define SCALE  1000          // 3 decimals ~ 2^10: 10 bits for the fraction
#endif
#define INV_K  10000         // Q12: K = 1e-4 = 1/10000

struct shell {mytype ax, ay, vx, vy, x, y;};
struct shell iterate(struct shell in, mytype dt);
