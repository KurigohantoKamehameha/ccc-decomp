/* 0x08894860 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A28C88;
extern "C" char D_089B8630[];
extern "C" int func_089A2734(int, void*);
extern "C" int func_08894860(void){ if (D_08A28C88 == 0) { return 0; } int r0 = func_089A2734((D_08A28C88 + 2140), (&D_089B8630)); return r0; }
