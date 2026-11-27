/* 0x0898C7FC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" int D_08A2BCA4;
extern "C" int _realloc_r(int, int, int);
extern "C" int realloc(int p0, int p1){ int r0 = _realloc_r(D_08A2BCA4, p0, p1); return r0; }
