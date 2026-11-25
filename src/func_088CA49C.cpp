/* 0x088CA49C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089BC9A4[];
extern "C" char D_089BC798[];
extern "C" int func_0890D4E0(void*);
extern "C" int func_089A4594(int, void*, int);
extern "C" int func_088CA49C(int p0){ func_0890D4E0((&D_089BC9A4)); int r1 = func_089A4594((p0 + 272), (&D_089BC798), 0); return r1; }
