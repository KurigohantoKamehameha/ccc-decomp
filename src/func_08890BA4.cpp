/* 0x08890BA4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_08890C0C(void*, int, int, int);
extern "C" void* func_08890BA4(void* p, int b, int c, int d){ func_08890C0C(p, b, c, d); return p; }
