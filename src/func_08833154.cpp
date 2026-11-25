/* 0x08833154 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A28440;
extern "C" char D_08A28448[];
extern "C" int D_08A28444;
extern "C" int func_0890C820(int, int, void*, int, int, int);
extern "C" int func_08833154(void){ int r0 = func_0890C820(D_08A28440, 0, (&D_08A28448), -1, 0, 0); D_08A28444 = r0; return 0x1; }
