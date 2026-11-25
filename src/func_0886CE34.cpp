/* 0x0886CE34 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
extern "C" {

typedef struct S1 S1;
struct S1;
struct S1
{
  int f0;
};
extern int func_08827D2C(int, int);
extern int func_0886CE34(S1 *p0)
{
  volatile int new_var;
  int new_var2;
  int r0;
  r0 = (new_var = p0->f0);
  new_var2 = 0x0;
  return func_08827D2C(r0, new_var2);
}

}
