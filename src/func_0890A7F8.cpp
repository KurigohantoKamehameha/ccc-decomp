/* 0x0890A7F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Loads a motion (mode 4) and initialises the holder. */
struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };
struct R { K* f0; };
extern "C" K* func_0890C820(void*, int, int, int, int, int);
extern "C" void func_0890AB0C(R*);
extern "C" void func_0890A7F8(R* r, void* src){ r->f0 = func_0890C820(src, 4, 0, -1, 0, 0); func_0890AB0C(r); }
