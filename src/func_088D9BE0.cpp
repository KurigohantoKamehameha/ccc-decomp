/* 0x088D9BE0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void* func_088D7A90(int, int, int, int);
extern "C" void func_088D92C0(void*, int);
extern "C" void func_088D9BE0(int a, int b, int c, int d){ void* p = func_088D7A90(a, b, c, d); if (p) func_088D92C0(p, a); }
