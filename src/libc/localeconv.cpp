/* 0x08992014 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" int D_08A2BCA4;
extern "C" int _localeconv_r(int);
extern "C" int localeconv(void){ int r0 = _localeconv_r(D_08A2BCA4); return r0; }
