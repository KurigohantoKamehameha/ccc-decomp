/* 0x0889B480 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B905C[];
extern "C" char D_089B8ED8[];
extern "C" int func_0890D4E0(void*);
extern "C" int func_089A2DD0(int, void*, int);
extern "C" int func_0889B480(int p0){ func_0890D4E0((&D_089B905C)); int r1 = func_089A2DD0((p0 + 332), (&D_089B8ED8), 0); return r1; }
