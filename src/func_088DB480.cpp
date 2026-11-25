/* 0x088DB480 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088DB2E4();
extern "C" int func_088DB440(int);
extern "C" int func_088DB480(void){ int r0 = func_088DB2E4(); int r1 = func_088DB440(r0); return r1; }
