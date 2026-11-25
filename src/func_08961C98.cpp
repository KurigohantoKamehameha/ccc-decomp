/* 0x08961C98 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x19C]; int v; };
extern "C" S* func_0895DFB8(int, int, int, int);
extern "C" int func_08961C98(int a, int b, int c, int d){ S* p = func_0895DFB8(a, b, c, d); if (!p) return 0; return p->v; }
