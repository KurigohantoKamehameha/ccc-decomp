/* 0x0890FB68 — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

extern float func_0890FB48(void *, float, float);
extern unsigned char func_0890FB68(void *a, float x, float y, float t)
{
  float new_var;
  new_var = func_0890FB48(a, x, y);
  return new_var <= t;
}

}

