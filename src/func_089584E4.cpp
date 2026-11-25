/* 0x089584E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_089580C8(int, int, int, int);
extern "C" void func_08958178(void*, int);
extern "C" void func_089584E4(int a, int b, int c, int d){ void* p = func_089580C8(a, b, c, d); if (p) func_08958178(p, a); }
