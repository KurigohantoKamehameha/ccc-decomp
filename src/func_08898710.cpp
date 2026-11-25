/* 0x08898710 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29338;
extern "C" int func_088B87F0(int, int);
extern "C" int func_088B6B50(int, int, int, int);
extern "C" int func_08898710(int p0){ func_088B87F0((p0 + 368), D_08A29338); func_088B87F0((p0 + 176), D_08A29338); func_088B87F0((p0 + 272), D_08A29338); func_088B6B50((p0 + 368), 0xB, 0, 0); int r4 = func_088B6B50((p0 + 176), 0x3, 0, 0); return r4; }
