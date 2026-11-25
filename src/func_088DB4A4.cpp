/* 0x088DB4A4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088DB3B4();
extern "C" int func_088DB2B4(int);
extern "C" int func_088DB4A4(void){ int r0 = func_088DB3B4(); int r1 = func_088DB2B4(r0); return r1; }
