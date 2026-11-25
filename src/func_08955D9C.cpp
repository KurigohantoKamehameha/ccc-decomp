/* 0x08955D9C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int func_08955700(void*, int);
extern "C" int func_08955D9C(int p0){ if (!(p0 == 0)) { int r1 = func_08955700((&D_08AF0CD0), 0x40); return r1; } int r0 = func_08955700((&D_08AF0CC0), 0x40); return r0; }
