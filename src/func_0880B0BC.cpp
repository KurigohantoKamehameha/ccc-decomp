/* 0x0880B0BC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089A8220[];
extern "C" int func_088FD8D0(int, void*, int);
extern "C" int func_0880B0BC(int p0, int p1){ int r0 = func_088FD8D0((p0 + 1008), (&D_089A8220), ((p1 != 0) & 0xFF)); return r0; }
