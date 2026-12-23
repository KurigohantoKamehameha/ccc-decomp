struct K { int a, b, c, d, e; float f14; };
struct R { K* f0; };
extern "C" float Motion_GetLength(R* r){ if (!r->f0) return 0.0f; return r->f0->f14; }
