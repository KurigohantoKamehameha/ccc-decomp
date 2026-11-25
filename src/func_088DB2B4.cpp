/* 0x088DB2B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088E41D0(int);
extern "C" int func_088E1B34(int);
extern "C" int func_088DB2B4(int p0){ func_088E41D0((p0 + 16)); int r1 = func_088E1B34(p0); return r1; }
