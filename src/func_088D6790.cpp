/* 0x088D6790 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088D6790(int p0, int p1){ if ((p1 < 10) == 0) { return 0; } return ((p0 + ((p1 << 7) - (p1 << 4))) + 8512); }
