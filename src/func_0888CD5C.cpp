/* 0x0888CD5C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_088B670C(void*, int, int, int);
extern "C" void* func_0888CD5C(void* p, int b, int c, int d){ func_088B670C(p, b, c, d); return p; }
