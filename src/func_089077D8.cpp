//FLAGS:-O2 -Xc=cp -Xsched=1
/* 0x089077D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp -Xsched=1.
 * Releases the held animation. */
struct K { int a, b, c, d, e; float f14; };
struct R { K* f0; };
extern "C" void func_0890C958(void*);
extern "C" void func_089077D8(R* r){ if (r->f0) { func_0890C958(r->f0); r->f0 = 0; } }
