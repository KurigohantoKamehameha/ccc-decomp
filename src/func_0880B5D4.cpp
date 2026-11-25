/* 0x0880B5D4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088FD8D0(int, int, int, int);
extern "C" void func_0880B5D4(int p0, int p1, int p2){ if (p1 == 0) { return; } func_088FD8D0((p0 + 1008), p1, ((p2 != 0) & 0xFF), (p0 + 1008)); return; }
