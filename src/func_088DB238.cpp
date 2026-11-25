/* 0x088DB238 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08B64DF8[];
extern "C" int func_088DB1E4();
extern "C" int func_088E41B8(void*, int);
extern "C" int func_088DB238(void){ int r0 = func_088DB1E4(); int r1 = func_088E41B8((&D_08B64DF8), (r0 + 16)); return r1; }
