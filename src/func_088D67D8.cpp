/* 0x088D67D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
extern "C" {

extern int func_088D67D8(int p0, int p1)
{
  int new_var;
  if ((p1 < 10) == 0)
  {
    return 0;
  }
  return (p0 + ((p1 + (new_var = p1 + p1)) << 2)) + 9812;
}

}
