/* 0x088B61D4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_088F06EC(int);
extern "C" int func_0890D438(int, int);
extern "C" int func_088B61D4(void){ func_088F06EC(0x13A); int r1 = func_0890D438(0x400, 0); return r1; }
