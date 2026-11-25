/* 0x088BA388 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_088B9E44(void*, int);
extern "C" int func_088BA3C8(void*, int, int);
extern "C" int func_088BA388(void* a, int b, int c){ return func_088BA3C8(a, func_088B9E44(a, b), c); }
