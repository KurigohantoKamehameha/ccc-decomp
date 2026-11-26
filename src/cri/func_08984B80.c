/* 0x08984B80 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0x4];
  int f4;
};
extern void func_08984B80(S1 *p0, int p1, int p2)
{
  int new_var2;
  int new_var;
  if (!(p2 == 0))
  {
  }
  new_var2 = p0->f4;
  new_var = (new_var2 + p2) - 1;
  new_var2 = (((unsigned int) new_var) / ((unsigned int) p2)) * p2;
  p0->f4 = new_var2 + p1;
  return;
}

