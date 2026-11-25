/* 0x088E3DD4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor: handle = NULL. */
struct H { int a, b; void* h; };
extern "C" H* func_088E3DD4(H* h){ h->h = 0; return h; }
