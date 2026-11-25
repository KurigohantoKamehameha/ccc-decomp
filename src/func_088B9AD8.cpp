/* 0x088B9AD8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_088E59CC(int);
extern "C" int func_088B9AD8(S1* p0){ if (p0->f0 == 0) { return 0; } func_088E59CC(p0->f0); p0->f0 = 0; return 0x1; }
