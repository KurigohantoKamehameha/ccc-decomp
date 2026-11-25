/* 0x08961B3C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xA0]; char v[4]; };
extern "C" S* func_0895DFB8(int, int, int, int);
extern "C" void* func_08961B3C(int a, int b, int c, int d){ S* p = func_0895DFB8(a, b, c, d); if (!p) return 0; return p->v; }
