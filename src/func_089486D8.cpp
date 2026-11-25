/* 0x089486D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08AF08B8[];
extern "C" int D_08AF08B0;
extern "C" int func_08999D20(void*, int, int);
extern "C" int func_089486D8(void){ int r0 = func_08999D20((&D_08AF08B8), -1, 0x4); D_08AF08B0 = 0; return r0; }
