#include "fixed.h"

int addfix(int a, int b) {return a + b;}

int mulfix(int a, int b)                 // (a/S).(b/S) = (a.b/S)/S
{ return (int)(((long long)a * b) / SCALE);
}

int divfix(int a, int b)                 // (a/S)/(b/S) = (a.S/b)/S
{ if (b == 0) return 0;
  return (int)(((long long)a * SCALE) / b);
}
