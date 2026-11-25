/* 0x08910440 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True if slot i is in use. */
extern "C" unsigned char D_08ADFB70[];
extern "C" int func_0891022C(int);
extern "C" int func_08910440(int i){ if (!func_0891022C(i)) return 0; return D_08ADFB70[i] != 0; }
