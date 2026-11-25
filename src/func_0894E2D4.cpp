/* 0x0894E2D4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_0894D910();
extern "C" int sceGuTexFunc(int, int);
extern "C" int sceGuTexFilter(int, int);
extern "C" int func_08997110(int, int, int, int);
extern "C" int func_0899728C(int, int, int, int, int);
extern "C" int sceGuScissor(int, int, int, int);
extern "C" int func_0894E2D4(int p0, int p1, int p2){ int r0 = func_0894D910(); sceGuTexFunc(0, 0); sceGuTexFilter(0x1, 0x1); func_08997110(0x1, 0, 0, 0); func_0899728C(0, p0, p1, p2, r0); int r5 = sceGuScissor(0, 0, 0x1E0, 0x110); return r5; }
