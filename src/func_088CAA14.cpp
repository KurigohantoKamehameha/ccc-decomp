/* 0x088CAA14 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x30]; char v[4]; };
extern "C" S* func_088CA968(int, int, int, int);
extern "C" void* func_088CAA14(int a, int b, int c, int d){ S* p = func_088CA968(a, b, c, d); if (!p) return 0; return p->v; }
