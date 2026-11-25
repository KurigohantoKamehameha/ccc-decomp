/* 0x0889AC50 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A28D70;
extern "C" char D_089B8EA8[];
extern "C" int func_089A2ED0(int, void*);
extern "C" int func_0889AC50(void){ if (D_08A28D70 == 0) { return 0; } int r0 = func_089A2ED0((D_08A28D70 + 332), (&D_089B8EA8)); return r0; }
