extern "C" {

typedef struct S1 S1;
typedef struct S2 S2;
struct S1;
struct S2;
struct S1
{
  S2 *f0;
};
struct S2
{
  char pad0[0x4];
  int f4;
};
extern int LayoutRes_ReturnCopy(int, int, int);
extern void func_088B9B28(S1 *p0, int p1)
{
  int new_var;
  new_var = p1;
  if (p0->f0 == 0)
  {
    return;
  }
  if (p0->f0->f4 == 0)
  {
    return;
  }
  LayoutRes_ReturnCopy(p1, p0->f0->f4, new_var);
  return;
}

}
