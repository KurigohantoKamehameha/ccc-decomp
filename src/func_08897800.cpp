/* 0x08897800 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08B65510;
extern "C" char D_089B8A98[];
extern "C" int func_089A2C38(int, void*);
extern "C" int func_08897800(void){ if (D_08B65510 == 0) { return 0; } int r0 = func_089A2C38((D_08B65510 + 764), (&D_089B8A98)); return r0; }
