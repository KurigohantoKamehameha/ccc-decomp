/* 0x08873780 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B4CE8[];
extern "C" int func_089A045C(int, void*, int);
extern "C" int func_08873780(int p0){ int r0 = func_089A045C((p0 + 160), (&D_089B4CE8), 0); return r0; }
