/* 0x0881F790 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_08820C04(int);
extern "C" int func_08828638(int, int);
extern "C" int func_0881F790(void){ int r0 = func_08820C04(0); int r1 = func_08828638(r0, 0x1); return r1; }
