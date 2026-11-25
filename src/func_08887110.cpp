/* 0x08887110 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A28B28;
extern "C" char D_089B73A0[];
extern "C" int func_089A16BC(int, void*);
extern "C" int func_08887110(void){ if (D_08A28B28 == 0) { return 0; } int r0 = func_089A16BC((D_08A28B28 + 2700), (&D_089B73A0)); return r0; }
