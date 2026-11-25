/* 0x0882688C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08824AB4(int, int);
extern "C" int func_08826834(int, int);
extern "C" int func_0882688C(int p0, int p1){ if (p0 < 0) { return 0; } if ((p0 < 530) == 0) { return 0; } int r0 = func_08824AB4(p0, (p0 < 530)); int r1 = func_08826834(p1, r0); return r1; }
