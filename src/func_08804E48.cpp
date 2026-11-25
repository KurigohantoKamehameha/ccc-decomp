/* 0x08804E48 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matched by decomp-permuter from a translator draft (tools/permcollect.py). */
extern "C" {

extern int func_08804E48(unsigned int p0, int p1)
{
  int new_var;
  new_var = p0 + p0;
  return ((p0 + new_var) + (p0 + new_var)) + p1;
}

}
