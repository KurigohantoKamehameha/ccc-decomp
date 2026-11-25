/* 0x08910490 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Value of slot i, 0 for an invalid slot. */
extern "C" int D_08ADFB7C[];
extern "C" int func_0891022C(int);
extern "C" int func_08910490(int i){ int r = 0; if (func_0891022C(i)) r = D_08ADFB7C[i]; return r; }
