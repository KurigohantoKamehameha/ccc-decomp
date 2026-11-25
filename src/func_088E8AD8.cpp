/* 0x088E8AD8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Calls the callback at +8; returns 1. */
struct CB { int a, b; void (*fn)(void); };
extern "C" int func_088E8AD8(CB* c){ c->fn(); return 1; }
