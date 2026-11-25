/* 0x08955E98 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int func_0895592C(void*, int);
extern "C" void func_08955E98(int p0){ if (p0 == 0) { return; } func_0895592C((&D_08AF0CC0), p0); func_0895592C((&D_08AF0CD0), p0); return; }
