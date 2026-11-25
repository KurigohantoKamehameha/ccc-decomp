/* 0x08878F40 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_08878F68(void*, int, int, int);
extern "C" void* func_08878F40(void* p, int b, int c, int d){ func_08878F68(p, b, c, d); return p; }
