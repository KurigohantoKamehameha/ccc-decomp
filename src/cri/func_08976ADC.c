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
