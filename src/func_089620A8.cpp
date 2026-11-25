/* 0x089620A8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_088E2CBC(int, int, int, int);
extern "C" int func_089620A8(int a, int b, int c, int d){ if (!func_088E2CBC(a, b, c, d)) return 1; return 0; }
