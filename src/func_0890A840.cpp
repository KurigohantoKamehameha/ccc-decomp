/* 0x0890A840 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Attaches an already loaded motion to the holder. */
struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };
struct R { K* f0; };
extern "C" void func_0890AB0C(R*);
extern "C" int func_0890A840(R* r, K* k){ if (!k) return 0; r->f0 = k; func_0890AB0C(r); return 1; }
