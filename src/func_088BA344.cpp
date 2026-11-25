/* 0x088BA344 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088E4D08(int, int, int);
extern "C" int func_088BA344(int p0, int p1){ if (!(p1 >= 0)) { return -1; } int r0 = func_088E4D08(p0, p1, p1); return r0; }
