/* 0x088987A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29338;
extern "C" int func_088B87F0(int, int);
extern "C" int func_088B6B50(int, int, int, int);
extern "C" int func_088987A0(int p0){ func_088B87F0((p0 + 656), D_08A29338); int r1 = func_088B6B50((p0 + 656), 0xC, 0x1, 0); return r1; }
