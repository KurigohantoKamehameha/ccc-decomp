/* 0x088BC93C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" int func_088BC93C(S1* p0){ if (!(p0 != 0)) { return -1; } return p0->f28; }
