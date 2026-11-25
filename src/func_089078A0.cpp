/* 0x089078A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Length of the held animation (+0x14), 0 when empty. */
struct K { int a, b, c, d, e; float f14; };
struct R { K* f0; };
extern "C" float func_089078A0(R* r){ if (!r->f0) return 0.0f; return r->f0->f14; }
