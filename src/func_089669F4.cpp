/* 0x089669F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A2B618;
extern "C" int func_088E41D0(int);
extern "C" int func_088E416C(int, int);
extern "C" int func_089669F4(int p0){ func_088E41D0((p0 + 20)); int r1 = func_088E416C(D_08A2B618, p0); return r1; }
