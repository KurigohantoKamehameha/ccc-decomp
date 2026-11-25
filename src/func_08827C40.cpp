/* 0x08827C40 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08827B4C(int, int, int, int, int);
extern "C" int func_08827C40(int p0, int p1, int p2){ int r0 = func_08827B4C(p0, p1, -1, -1, (p2 & 0xFF)); return r0; }
