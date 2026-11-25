/* 0x0889D2B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_0889D2DC(void*, int, int, int);
extern "C" void* func_0889D2B4(void* p, int b, int c, int d){ func_0889D2DC(p, b, c, d); return p; }
