/* 0x08960DB0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_089A6290(int, int);
extern "C" int func_089A6438(int, int);
extern "C" int func_08960DB0(int p0){ func_089A6290((p0 + 336), 0x80); int r1 = func_089A6438((p0 + 348), 0x20); return r1; }
