/* 0x088B7E9C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_088B894C(void*, int, int, int);
extern "C" int func_088B7E54(void*, int);
extern "C" int func_088B7E9C(void* a, int b, int c, int d){ return func_088B7E54(a, func_088B894C(a, b, c, d)); }
