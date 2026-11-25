/* 0x088B6F70 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_088B894C(void*, int);
extern "C" int func_088B6F2C(void*, int, int);
extern "C" int func_088B6F70(void* a, int b, int c){ return func_088B6F2C(a, func_088B894C(a, b), c); }
