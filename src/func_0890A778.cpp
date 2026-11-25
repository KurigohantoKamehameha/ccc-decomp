/* 0x0890A778 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Releases the held motion. */
struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };
struct R { K* f0; };
extern "C" void func_0890C958(void*);
extern "C" void func_0890A778(R* r){ if (r->f0) { func_0890C958(r->f0); r->f0 = 0; } }
