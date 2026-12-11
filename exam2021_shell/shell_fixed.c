// Q6: state at time n+1 from the state at time n (fixed point)
#include "shell_fixed.h"

mytype addfix(mytype a, mytype b) {return a + b;}

mytype mulfix(mytype a, mytype b)        // (a/S).(b/S) = (a.b/S)/S
{ long long tmp = (long long)a * (long long)b;
  return (mytype)(tmp / SCALE);
}

struct shell iterate(struct shell in, mytype dt)
{ struct shell out;
  out.ax = in.ax;
  out.ay = in.ay;
#ifdef DRAG
  out.vx = addfix(in.vx, mulfix(out.ax - mulfix(in.vx, in.vx) / INV_K, dt)); // Q12: -K.vx^2, K=1/10000
#else
  out.vx = addfix(in.vx, mulfix(out.ax, dt));
#endif
  out.vy = addfix(in.vy, mulfix(out.ay, dt));
  out.x  = addfix(in.x,  mulfix(out.vx, dt));
  out.y  = addfix(in.y,  mulfix(out.vy, dt));
  return out;
}
