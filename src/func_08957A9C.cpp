/* 0x08957A9C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_08957C88(int, int, int, int);
extern "C" int func_08957A9C(int a, int b, int c, int d){ if (func_08957C88(a, b, c, d)) return 1; return 0; }
