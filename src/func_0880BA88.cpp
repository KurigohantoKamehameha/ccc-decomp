/* 0x0880BA88 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x980]; int f980; };
extern "C" int func_0880BA88(S1* p0){ if (!((p0->f980 & 0x1) != 0)) { return 0x1; } return (p0->f980 & 0x2); }
