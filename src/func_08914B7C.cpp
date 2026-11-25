/* 0x08914B7C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x5A0]; int f5A0; };
extern "C" int func_08914BC0(S1*, int);
extern "C" int func_08914B7C(S1* p0){ if (p0->f5A0 < 0) { return 0; } int r0 = func_08914BC0(p0, p0->f5A0); if (r0 != 0) { return 0; } return 0x1; }
