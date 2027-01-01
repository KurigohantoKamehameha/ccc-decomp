#include "game/addr.h"
extern int D_08AF1434;
extern int func_08976ADC(void *p0, int p1)
{
  int (*new_var)(void *, int);
  new_var = (int (*)(void *, int))AS_POINTER( D_08AF1434);
  if (D_08AF1434 == 0)
  {
    return 0;
  }
  int r0 = new_var(p0, p1);
  return r0;
}
