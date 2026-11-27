/* 0x0898C30C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" int D_08A2BCA4;
extern "C" int _strtol_r(int, int, int, int);
extern "C" int strtol(int p0, int p1, int p2){ int r0 = _strtol_r(D_08A2BCA4, p0, p1, p2); return r0; }
