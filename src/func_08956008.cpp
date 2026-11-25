/* 0x08956008 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int func_08956BB0();
extern "C" int func_08955CDC(void*, int);
extern "C" int func_08956008(int p0){ if (!(p0 == 0)) { int r0 = func_08956BB0(); if (!(r0 == 0)) { int r2 = func_08955CDC((&D_08AF0CD0), p0); if (!(r2 != 0)) { int r3 = func_08955CDC((&D_08AF0CC0), p0); return r3; } return 0x1; } int r1 = func_08955CDC((&D_08AF0CC0), p0); return r1; } return 0; }
