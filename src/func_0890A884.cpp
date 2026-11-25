/* 0x0890A884 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Last frame time of the held motion (frames - 1), 0 when empty. */
struct Key { float t; int a, b; };
struct Tr { int w[8]; int n; int p; Key* keys; int p2; };
struct K { int a, b; float f8; int c, d; Tr* f14; };
struct R { K* f0; };
extern "C" float func_0890A884(R* r){ if (!r->f0) return 0.0f; return r->f0->f8 - 1.0f; }
