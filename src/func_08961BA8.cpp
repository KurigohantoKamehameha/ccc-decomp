/* 0x08961BA8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xA0]; int v; };
extern "C" S* func_0895DFB8(int, int, int, int);
extern "C" int func_08961BA8(int a, int b, int c, int d){ S* p = func_0895DFB8(a, b, c, d); if (!p) return 0; return p->v; }
