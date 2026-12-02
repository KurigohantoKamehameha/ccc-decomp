extern int D_08AF1430;
extern int func_08976AB0(void)
{
  int (*new_var)(void);
  new_var = (int (*)(void)) D_08AF1430;
  if (D_08AF1430 == 0)
  {
    return 0;
  }
  int r0 = new_var();
  return r0;
}
