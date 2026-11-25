/* 0x08916AE4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" int func_08916B4C();
extern "C" int func_08916AE4(S1* p0){ p0->f1C = 0; func_08916B4C(); return 0; }
