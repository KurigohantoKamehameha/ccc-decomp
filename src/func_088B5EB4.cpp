/* 0x088B5EB4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29210;
extern "C" int func_088B6170(int);
extern "C" int func_088B5EB4(void){ if (!(D_08A29210 == 0)) { int r0 = func_088B6170(D_08A29210); return (r0 & 0xFF); } return 0x1; }
