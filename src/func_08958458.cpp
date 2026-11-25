/* 0x08958458 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_089580C8(int, int, int, int);
extern "C" void func_089580D4(void*, int);
extern "C" void func_08958458(int a, int b, int c, int d){ void* p = func_089580C8(a, b, c, d); if (p) func_089580D4(p, a); }
