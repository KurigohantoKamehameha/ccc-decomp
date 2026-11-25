/* 0x08887B14 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B74E8[];
extern "C" char D_089B73D0[];
extern "C" int func_0890D4E0(void*);
extern "C" int func_089A156C(int, void*, int);
extern "C" int func_08887B14(int p0){ func_0890D4E0((&D_089B74E8)); int r1 = func_089A156C((p0 + 2700), (&D_089B73D0), 0); return r1; }
