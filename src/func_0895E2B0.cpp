/* 0x0895E2B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int func_0890DA38(int, int, int, int);
extern "C" int func_0895E2B0(int a, int b, int c, int d){ if (!func_0890DA38(a, b, c, d)) return 1; return 0; }
