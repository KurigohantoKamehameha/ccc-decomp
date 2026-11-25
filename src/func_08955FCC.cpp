/* 0x08955FCC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int func_08955C10(void*);
extern "C" int func_08955FCC(int p0){ if (!(p0 == 0)) { int r1 = func_08955C10((&D_08AF0CD0)); return r1; } int r0 = func_08955C10((&D_08AF0CC0)); return r0; }
