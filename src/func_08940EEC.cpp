/* 0x08940EEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08946D48(int);
extern "C" int func_089989B8(int, int);
extern "C" int func_08998924(int, int, float);
extern "C" int func_08940EEC(int p0, float x0){ func_08946D48(p0); func_089989B8(p0, p0); int r2 = func_08998924(p0, p0, x0); return r2; }
