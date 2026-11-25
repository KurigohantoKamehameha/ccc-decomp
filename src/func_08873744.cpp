/* 0x08873744 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B4CE0[];
extern "C" int func_088F06EC(int);
extern "C" int func_089A045C(int, void*, int);
extern "C" int func_08873744(int p0){ func_088F06EC(0x193); int r1 = func_089A045C((p0 + 160), (&D_089B4CE0), 0); return r1; }
