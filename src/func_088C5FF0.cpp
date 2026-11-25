/* 0x088C5FF0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_088C6044(void*, int, int, int);
extern "C" void* func_088C5FF0(void* p, int b, int c, int d){ func_088C6044(p, b, c, d); return p; }
