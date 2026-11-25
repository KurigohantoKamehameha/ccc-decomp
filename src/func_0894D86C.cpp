/* 0x0894D86C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
extern "C" {

typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0x4];
  int f4;
};
extern S1 D_08AF08E8;
extern int D_08AF08F8;
inline int inline_fn(int arg0, int arg1, int arg2, int arg3)
{
  return (arg0 << arg1) + (arg2 << arg3);
}

extern int func_0894D86C(int p0)
{
  if (((p0 << 16) >> 16) < 0)
  {
    return 0;
  }
  if ((((p0 << 16) >> 16) < D_08AF08E8.f4) == 0)
  {
    return 0;
  }
  return D_08AF08F8 + inline_fn((p0 << 16) >> 16, 6, (p0 << 16) >> 16, 4);
}

}
