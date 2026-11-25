/* 0x08940EAC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08946D48(int);
extern "C" int func_08998824(int, int, int);
extern "C" int func_08940EAC(int p0, int p1){ func_08946D48(p0); int r1 = func_08998824(p0, p0, p1); return r1; }
