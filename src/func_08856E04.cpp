/* 0x08856E04 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
extern "C" {

typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0x740];
  int f740;
};
extern int func_088B6C88(S1 *, int, int);
inline int inline_fn(S1 *arg0)
{
  return arg0->f740;
}

extern int func_08856E04(S1 *p0)
{
  int new_var;
  volatile char pad;
  new_var = 0x3;
  if (inline_fn(p0) != new_var)
  {
    return 0;
  }
  int r0 = func_088B6C88(p0, inline_fn(p0), new_var);
  if (r0 == 0)
  {
    return 0;
  }
  return 0x1;
}

}
