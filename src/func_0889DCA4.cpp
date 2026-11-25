/* 0x0889DCA4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B9970[];
extern "C" char D_089B9228[];
extern "C" int func_0890D4E0(void*);
extern "C" int func_089A3080(int, void*, int);
extern "C" int func_0889DCA4(int p0){ func_0890D4E0((&D_089B9970)); int r1 = func_089A3080((p0 + 560), (&D_089B9228), 0); return r1; }
