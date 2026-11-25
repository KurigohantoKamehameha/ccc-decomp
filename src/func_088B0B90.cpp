/* 0x088B0B90 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089BB0F4[];
extern "C" char D_089BAD00[];
extern "C" int func_0890D4E0(void*);
extern "C" int func_089A40B0(int, void*, int);
extern "C" int func_088B0B90(int p0){ func_0890D4E0((&D_089BB0F4)); int r1 = func_089A40B0((p0 + 3980), (&D_089BAD00), 0); return r1; }
