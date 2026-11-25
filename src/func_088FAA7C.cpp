/* 0x088FAA7C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor: clears the resource pointer. */
struct R { void* f0; };
extern "C" R* func_088FAA7C(R* r){ r->f0 = 0; return r; }
