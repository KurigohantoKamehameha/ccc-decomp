/* 0x08944084 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08998B70(int);
extern "C" int func_0893F920(int, int, int);
extern "C" int func_08944084(int p0, int p1, int p2){ func_08998B70(p0); func_0893F920(p1, p0, p2); return 0x1; }
