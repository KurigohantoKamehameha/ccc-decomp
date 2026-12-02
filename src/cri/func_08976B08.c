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
