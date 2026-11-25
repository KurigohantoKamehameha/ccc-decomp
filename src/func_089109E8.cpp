/* 0x089109E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Reads entry i of the int table D_08ADFB88. */
extern "C" int D_08ADFB88[];
extern "C" int func_089109E8(int i){ return D_08ADFB88[i]; }
