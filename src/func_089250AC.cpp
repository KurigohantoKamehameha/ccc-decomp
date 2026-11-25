/* 0x089250AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x44]; int f44; };
extern "C" int func_089250AC(S1* p0, int p1){  return (p0->f44 + p1); }
