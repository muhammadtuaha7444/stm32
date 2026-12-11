// Q1: shell state with floating point numbers
#define mytype float
#define SCALE  1                          // no scaling for float
#define K      1e-4                       // Q12: drag coefficient (1/m)

struct shell {mytype ax, ay, vx, vy, x, y;};
struct shell iterate(struct shell in, mytype dt);
