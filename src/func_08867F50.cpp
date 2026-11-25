/* 0x08867F50 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08866618(int, int);
extern "C" int func_088432C4(int, int);
extern "C" int func_08867F50(int p0, int p1, int p2){ int r0 = func_08866618(p0, p2); if (r0 == 0) { return r0; } func_088432C4(p0, p1); return r0; }
