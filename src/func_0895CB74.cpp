/* 0x0895CB74 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08A1FC50[];
extern "C" int D_08A2B578;
extern "C" char D_08A1FC6C[];
extern "C" int D_08A2B57C;
extern "C" int func_0890C820(void*, int, int, int, int, int);
extern "C" int func_0895CB74(void){ int r0 = func_0890C820((&D_08A1FC50), 0, 0, -1, 0, 0); D_08A2B578 = r0; int r1 = func_0890C820((&D_08A1FC6C), 0, 0, -1, 0, 0); D_08A2B57C = r1; return 0x1; }
