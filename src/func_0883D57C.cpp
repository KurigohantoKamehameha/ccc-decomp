/* 0x0883D57C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B097C[];
extern "C" int func_0883C7B8(int, void*);
extern "C" int func_0883C828(int);
extern "C" int func_0890DC54(int, int, int, int, int);
extern "C" int func_0883D57C(int p0){ func_0883C7B8((p0 + 140), (&D_089B097C)); int r1 = func_0883C828((p0 + 140)); int r2 = func_0890DC54(r1, 0, -1, 0, 0); return r2; }
