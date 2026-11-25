/* 0x0883C604 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_0883C62C(void*, int, int, int);
extern "C" void* func_0883C604(void* p, int b, int c, int d){ func_0883C62C(p, b, c, d); return p; }
