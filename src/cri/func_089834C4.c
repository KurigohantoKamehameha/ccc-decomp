#ifdef CCC_BIG_ENDIAN
long long func_089834A8(void *);
#else
int func_089834A8(void *);
#endif
int func_089834C4(void *p)
{
  int r = 0;
  int new_var;
  if (p)
  {
    r = func_089834A8(p);
  }
  new_var = r + 0x1E8;
  r = new_var;
  return r;
}
