/* 0x08976B08 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

extern int D_08AF1438;
extern int func_08976B08(void)
{
  int (*new_var)(void);
  new_var = (int (*)(void)) D_08AF1438;
  if (D_08AF1438 == 0)
  {
    return 0;
  }
  int r0 = new_var();
  return r0;
}

