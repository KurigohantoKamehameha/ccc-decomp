/* 0x089142A8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
extern "C" {

typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0x314];
  unsigned char f314;
};
extern char D_08B64380[];
extern int func_0890E8CC(void *, int, int);
extern int func_089142A8(S1 *p0)
{
  S1 *new_var3;
  int new_var2;
  char (*new_var)[];
  unsigned char new_var4;
  new_var3 = p0;
  new_var3->f314 = 0;
  new_var4 = 0x1;
  new_var = &D_08B64380;
  new_var2 = 0x0;
  int r0 = func_0890E8CC(new_var, new_var4, new_var2);
  return r0;
}

}
