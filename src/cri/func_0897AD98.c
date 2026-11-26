/* 0x0897AD98 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */

typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0xB4];
  int fB4;
};
extern void func_0897C1E8(S1 *);
extern void func_0897C2D8();
extern void func_08985F94(int);
extern int func_0897AE68(S1 *);
extern int func_0897AD98(S1 *p0)
{
  int new_var2;
  int new_var;
  new_var2 = p0 || p0->fB4;
  if (p0->fB4 == 1)
  {
    do
    {
      func_0897C1E8(p0);
      new_var = 10;
      func_0897C2D8();
      func_08985F94(new_var);
    }
    while (p0->fB4 == 1);
    int r3 = func_0897AE68(p0);
    return r3;
  }
  int r4 = func_0897AE68(p0);
  if (new_var2)
  {
    return r4;
  }
  else
  {
    return r4;
  }
}

