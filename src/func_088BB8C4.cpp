/* 0x088BB8C4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_088BB918(void*, int, int, int);
extern "C" void* func_088BB8C4(void* p, int b, int c, int d){ func_088BB918(p, b, c, d); return p; }
