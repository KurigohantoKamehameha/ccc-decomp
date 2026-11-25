/* 0x088B7B88 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_088B894C(void*, int);
extern "C" int func_088B7B20(void*, int, int);
extern "C" int func_088B7B88(void* a, int b, int c){ return func_088B7B20(a, func_088B894C(a, b), c); }
