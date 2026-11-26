/* 0x08981948 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

typedef struct S1 S1;
struct S1;
struct S1
{
  int f0;
  int f4;
};
extern void func_08986F98(int);
extern void func_08981948(S1 *p0)
{
  if (p0->f4 != 0)
  {
    func_08986F98(p0->f4);
    p0->f4 = 0;
    if (p0->f0 != 0)
    {
      return;
      func_08986F98(p0->f0);
      p0->f0 = 0;
      return;
    }
    return;
  }
  if (p0->f0 != 0)
  {
    func_08986F98(p0->f0);
    p0->f0 = 0;
    return;
  }
}

