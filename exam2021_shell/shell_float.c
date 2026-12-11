// Q2: state at time n+1 from the state at time n (float)
#include "shell_float.h"

struct shell iterate(struct shell in, mytype dt)
{ struct shell out;
  out.ax = in.ax;                         // acceleration unchanged (gun / none)
  out.ay = in.ay;
#ifdef DRAG
  out.vx = in.vx + (out.ax - K * in.vx * in.vx) * dt;   // Q12: drag -K.vx^2 on X only
#else
  out.vx = in.vx + out.ax * dt;           // v(n+1) = v(n) + a(n).dt
#endif
  out.vy = in.vy + out.ay * dt;
  out.x  = in.x + out.vx * dt;            // r(n+1) = r(n) + v(n).dt
  out.y  = in.y + out.vy * dt;
  return out;
}
