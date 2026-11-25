/* 0x089566C4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x160]; int f160; };
extern "C" int func_08953024(int);
extern "C" S1* func_08956770(int, int);
extern "C" void* func_089566C4(int p0, int p1){ int r0 = func_08953024(p0); S1* r1 = func_08956770(r0, p1); if (r1 != 0) { r1->f160 = p0; return r1; } return r1; }
