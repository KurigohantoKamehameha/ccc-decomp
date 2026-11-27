/* 0x0898C824 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" int D_08A2BCA4;
extern "C" int _malloc_r(int, int);
extern "C" int malloc(int p0){ int r0 = _malloc_r(D_08A2BCA4, p0); return r0; }
