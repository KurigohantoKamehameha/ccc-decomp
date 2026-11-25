/* 0x08894F14 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B87F4[];
extern "C" char D_089B8660[];
extern "C" int func_0890D4E0(void*);
extern "C" int func_089A264C(int, void*, int);
extern "C" int func_08894F14(int p0){ func_0890D4E0((&D_089B87F4)); int r1 = func_089A264C((p0 + 2140), (&D_089B8660), 0); return r1; }
