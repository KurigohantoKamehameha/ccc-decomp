/* 0x08856860 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_08856888(void*, int, int, int);
extern "C" void* func_08856860(void* p, int b, int c, int d){ func_08856888(p, b, c, d); return p; }
