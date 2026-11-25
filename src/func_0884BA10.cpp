/* 0x0884BA10 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
extern "C" int D_08A29AA0;
extern "C" int func_0884B8FC();
extern "C" int func_08911DD8(int, int, int);
extern "C" int func_0884BA10(void){ int ret = 0x0; int r0 = func_0884B8FC(); if (!(r0 == -1)) { func_08911DD8(D_08A29AA0, r0, D_08A29AA0); ret = 0x1; } return ret; }
