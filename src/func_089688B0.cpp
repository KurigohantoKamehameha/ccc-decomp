/* 0x089688B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_08967710(int, int, int, int);
extern "C" void func_08967AA8(void*, int);
extern "C" void func_089688B0(int a, int b, int c, int d){ void* p = func_08967710(a, b, c, d); if (p) func_08967AA8(p, a); }
