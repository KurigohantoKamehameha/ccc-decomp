/* 0x088E3EA4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Handle getter. */
struct H { int a, b; void* h; };
extern "C" void* func_088E3EA4(H* h){ return h->h; }
