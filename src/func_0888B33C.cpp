/* 0x0888B33C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_0888B364(void*, int, int, int);
extern "C" void* func_0888B33C(void* p, int b, int c, int d){ func_0888B364(p, b, c, d); return p; }
