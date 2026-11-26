/* 0x08980C10 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

extern int func_08980BE0(int);
extern int func_08980C10(int p0, int p1)
{
  if (((signed char) p0) == ((signed char) p1))
  {
    return 0;
  }
  int r0 = func_08980BE0((signed char) p0);
  int r1 = func_08980BE0((signed char) p1);
  if (1)
  {
    if (r0 == r1)
    {
      return 0;
    }
    return (!((r1 < r0) == 0)) ? (1) : (-1);
  }
}

