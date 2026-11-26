/* 0x08976ADC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

extern int D_08AF1434;
extern int func_08976ADC(void)
{
  int (*new_var)(void);
  new_var = (int (*)(void)) D_08AF1434;
  if (D_08AF1434 == 0)
  {
    return 0;
  }
  int r0 = new_var();
  return r0;
}

