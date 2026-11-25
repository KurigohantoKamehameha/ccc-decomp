/* 0x08804E38 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" S1* D_08AF5E0C;
extern "C" int func_08804E38(void){ return D_08AF5E0C->f0; }
