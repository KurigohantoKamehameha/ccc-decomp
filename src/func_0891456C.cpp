/* 0x0891456C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
extern "C" {

typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0x690];
  unsigned char f690;
};
extern char D_08B64380[];
extern int func_0890E8CC(void *, int, int);
extern int func_0891456C(S1 *p0)
{
  int new_var;
  int new_var2;
  int new_var3;
  new_var3 = 0x1;
  new_var = 0x0 ^ 0;
  p0->f690 = 0;
  new_var2 = func_0890E8CC(&D_08B64380, new_var3, new_var);
  int r0 = new_var2;
  return r0;
}

}
