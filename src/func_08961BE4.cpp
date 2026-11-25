/* 0x08961BE4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x88]; char v[4]; };
extern "C" S* func_0895DFB8(int, int, int, int);
extern "C" void* func_08961BE4(int a, int b, int c, int d){ S* p = func_0895DFB8(a, b, c, d); if (!p) return 0; return p->v; }
