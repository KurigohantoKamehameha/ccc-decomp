/* 0x08955EDC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int func_089559C0(void*);
extern "C" int func_08955EDC(void){ int r0 = func_089559C0((&D_08AF0CC0)); int r1 = func_089559C0((&D_08AF0CD0)); return (r0 + r1); }
