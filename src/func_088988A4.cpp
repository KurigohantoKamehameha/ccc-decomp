/* 0x088988A4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29338;
extern "C" int func_088B87AC(int, int, int);
extern "C" int func_088B87F0(int, int, int);
extern "C" int func_088988A4(int p0, int p1){ if (!((p1 & 0xFF) == 0)) { int r1 = func_088B87F0((p0 + 368), D_08A29338, D_08A29338); return r1; } int r0 = func_088B87AC((p0 + 368), D_08A29338, D_08A29338); return r0; }
