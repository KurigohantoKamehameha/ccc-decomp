/* 0x08966020 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08A20200[];
extern "C" int D_08A2B608;
extern "C" int func_0890C820(void*, int, int, int, int, int);
extern "C" int func_08966020(void){ int r0 = func_0890C820((&D_08A20200), 0, 0, -1, 0, 0); D_08A2B608 = r0; return 0x1; }
