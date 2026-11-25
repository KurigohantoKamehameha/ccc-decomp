/* 0x0886CBCC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088711A4(int, int);
extern "C" int func_0886D08C(int, int);
extern "C" int func_0886D178(int, int);
extern "C" int func_0886D1D0(int, int);
extern "C" int func_0886CBCC(int p0, int p1){ func_088711A4(p0, (p1 & 0xFF)); func_0886D08C(p0, (p1 & 0xFF)); func_0886D178(p0, (p1 & 0xFF)); int r3 = func_0886D1D0(p0, (p1 & 0xFF)); return r3; }
