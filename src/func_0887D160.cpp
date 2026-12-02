/* 0x0887D160 — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

extern void func_0887D160(void *t, int i, int *out)
{
  int new_var;
  int v = -1;
  if ((i >= 0) && (i <= (new_var = 7)))
  {
    new_var = i;
    v = (new_var + 0x13E) << 16;
  }
  *out = v;
}

}

