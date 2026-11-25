/* 0x08961414 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_0895DFB8(int, int, int, int);
extern "C" void func_08962558(void*, int);
extern "C" void func_08961414(int a, int b, int c, int d){ void* p = func_0895DFB8(a, b, c, d); if (p) func_08962558(p, a); }
