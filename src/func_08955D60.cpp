/* 0x08955D60 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int func_08956BB0();
extern "C" void* func_08955D60(void){ int r0 = func_08956BB0(); if (!(r0 == 0)) { return (&D_08AF0CD0); } return (&D_08AF0CC0); }
