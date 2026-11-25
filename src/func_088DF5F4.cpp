/* 0x088DF5F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
extern "C" {

typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0xE8];
  int fE8;
};
extern int func_08805E14(int, int);
extern void func_088DF5F4(S1 *p0)
{
  int new_var;
  new_var = -1;
  if (p0->fE8 == new_var)
  {
    return;
  }
  func_08805E14(p0->fE8, new_var);
  return;
}

}
