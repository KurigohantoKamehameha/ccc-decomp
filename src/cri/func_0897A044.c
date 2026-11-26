/* 0x0897A044 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

extern int D_08AF1478;
extern volatile int D_08AF1470;
extern volatile unsigned int D_08AF1474;
extern int D_08AF147C;
extern int func_0897A044(int p0, int p1, int p2)
{
  D_08AF1478 = p2;
  D_08AF1470 = p0;
  D_08AF1474 = p1;
  if (!(p1 == 1))
  {
    D_08AF147C = 1;
    return 0;
  }
  if (!((p0 < 2) != 0))
  {
    D_08AF147C = p1;
    return 0;
  }
  return 0;
}

