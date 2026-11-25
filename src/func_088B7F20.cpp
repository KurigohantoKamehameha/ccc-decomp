/* 0x088B7F20 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_088B894C(void*, int);
extern "C" int func_088B7ECC(void*, int, int);
extern "C" int func_088B7F20(void* a, int b, int c){ return func_088B7ECC(a, func_088B894C(a, b), c); }
