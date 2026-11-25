/* 0x088B9B28 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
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
extern int func_088E4838(int, int, int);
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
  func_088E4838(p1, p0->f0->f4, new_var);
  return;
}

}
