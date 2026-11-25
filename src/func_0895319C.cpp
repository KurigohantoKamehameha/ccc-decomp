/* 0x0895319C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; unsigned short f4; };
extern "C" int func_08953114(S1*);
extern "C" int func_0895319C(int p0, S1* p1){ if (p1 == 0) { return 0; } int r0 = func_08953114(p1); if (r0 == 0) { return 0; } if (p1->f4 != 0x64) { return 0; } return 0x1; }
