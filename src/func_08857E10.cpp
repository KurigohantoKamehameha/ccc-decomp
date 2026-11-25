/* 0x08857E10 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08856888(int);
extern "C" int func_088568A0(int, int, int);
extern "C" int func_08857E10(int p0, int p1, int p2){ func_08856888((p0 + 1840)); int r1 = func_088568A0((p0 + 1840), p1, p2); return r1; }
