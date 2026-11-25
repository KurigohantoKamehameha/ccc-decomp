/* 0x08910A00 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Reads entry i of the byte table D_08ADFB84. */
extern "C" unsigned char D_08ADFB84[];
extern "C" unsigned char func_08910A00(int i){ return D_08ADFB84[i]; }
