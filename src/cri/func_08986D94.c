#include "game/addr.h"
UAddr func_08986D94(unsigned int a, unsigned int b)
{
  unsigned int r = a % b;
  long long new_var;
  if (r != 0)
  {
    new_var = b - r;
    return a + new_var;
  }
  return a;
}
