/* 0x0889D3B8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_0889D3E0(void*, int, int, int);
extern "C" void* func_0889D3B8(void* p, int b, int c, int d){ func_0889D3E0(p, b, c, d); return p; }
