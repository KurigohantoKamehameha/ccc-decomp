/* 0x0895A000 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_08959A78(int, int, int, int);
extern "C" void func_08959C68(void*, int);
extern "C" void func_0895A000(int a, int b, int c, int d){ void* p = func_08959A78(a, b, c, d); if (p) func_08959C68(p, a); }
