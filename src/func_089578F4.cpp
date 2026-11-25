/* 0x089578F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_0896BF74(int, int, int, int);
extern "C" int func_089578F4(int a, int b, int c, int d){ if (func_0896BF74(a, b, c, d)) return 1; return 0; }
