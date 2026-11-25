/* 0x088E8B8C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Stores the value at +8 in a global; returns 1. */
struct CB { int a, b; int v; };
extern "C" int D_08B69B20;
extern "C" int func_088E8B8C(CB* c){ D_08B69B20 = c->v; return 1; }
