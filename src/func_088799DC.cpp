/* 0x088799DC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B6268[];
extern "C" char D_089B53A8[];
extern "C" int func_0890D4E0(void*);
extern "C" int func_089A0C98(int, void*, int);
extern "C" int func_088799DC(int p0){ func_0890D4E0((&D_089B6268)); int r1 = func_089A0C98((p0 + 256), (&D_089B53A8), 0); return r1; }
