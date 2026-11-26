/* 0x0896E810 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

extern char D_08A21534[1];
extern int D_08AF0D00;
extern int func_08973068(void *, int, int);
extern int func_089848EC(int, void *);
extern int func_08972F80(int, int);
extern int criFs_BeginGroup(int p0, int p1)
{
  int l0;
  func_08973068(&l0, 0, 0);
  if (l0 != 0)
  {
    func_089848EC(0, &D_08A21534);
    return -1;
  }
  func_08972F80(p0, p1);
  if (D_08AF0D00 != 0)
  {
    ((int (*)(int, int)) D_08AF0D00)(p0, p1);
  }
  return 0;
  return 0;
}

