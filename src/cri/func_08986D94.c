/* 0x08986D94 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

unsigned int func_08986D94(unsigned int a, unsigned int b)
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

