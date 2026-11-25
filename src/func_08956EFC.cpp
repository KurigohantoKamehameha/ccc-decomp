/* 0x08956EFC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_08967688(int, int, int, int);
extern "C" int func_08956EFC(int a, int b, int c, int d){ if (func_08967688(a, b, c, d)) return 1; return 0; }
