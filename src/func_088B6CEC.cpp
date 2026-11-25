/* 0x088B6CEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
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
  char pad0[0x20];
  int f20;
};
extern int func_088B6CEC(S1 *p0)
{
  short new_var;
  if (p0->f0 == 0)
  {
    return 0;
  }
  new_var = ((unsigned int) (p0->f0->f20 >> 8)) >> 24;
  return (p0->f0->f20 + new_var) >> 8;
}

}
