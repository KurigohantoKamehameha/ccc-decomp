/* 0x088BA3C8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088E4CD4(int, int, int, int);
extern "C" void func_088BA3C8(int p0, int p1, int p2){ if (p1 < 0) { return; } func_088E4CD4(p0, p1, p2, p2); return; }
