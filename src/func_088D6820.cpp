/* 0x088D6820 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
extern "C" {

extern int func_088D6820(int p0, int p1)
{
  unsigned long new_var3;
  int new_var;
  int new_var2;
  new_var = p0;
  if ((p1 < 15) == 0)
  {
    return 0;
  }
  new_var2 = new_var;
  new_var3 = p1 + p1;
  return (new_var2 + ((p1 + new_var3) << 2)) + 9632;
}

}
