/* 0x088B70A8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_088B894C(void*, int, int, int);
extern "C" int func_088B705C(void*, int);
extern "C" int func_088B70A8(void* a, int b, int c, int d){ return func_088B705C(a, func_088B894C(a, b, c, d)); }
