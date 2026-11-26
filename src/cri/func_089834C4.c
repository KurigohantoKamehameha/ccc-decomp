/* 0x089834C4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

int func_089834A8(void *);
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

