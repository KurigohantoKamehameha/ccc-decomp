/* 0x088AFEEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08B655B0;
extern "C" char D_08A290C0[];
extern "C" int func_08987F38(void*);
extern "C" int func_088AFEEC(void){ D_08B655B0 = 0; int r0 = func_08987F38((&D_08A290C0)); return r0; }
