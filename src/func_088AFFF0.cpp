/* 0x088AFFF0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A290D0;
extern "C" char D_089BACD0[];
extern "C" int func_089A416C(int, void*);
extern "C" int func_088AFFF0(void){ if (D_08A290D0 == 0) { return 0; } int r0 = func_089A416C((D_08A290D0 + 3980), (&D_089BACD0)); return r0; }
