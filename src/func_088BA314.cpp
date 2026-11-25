/* 0x088BA314 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_088B9E44(void*, int, int, int);
extern "C" int func_088BA344(void*, int);
extern "C" int func_088BA314(void* a, int b, int c, int d){ return func_088BA344(a, func_088B9E44(a, b, c, d)); }
