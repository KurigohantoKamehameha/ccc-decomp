/* 0x08912D60 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True if flag i of D_08ADFB90 is set. */
extern "C" unsigned char D_08ADFB90[];
extern "C" int func_08912D60(void* o, int i){ if (D_08ADFB90[i]) return 1; return 0; }
