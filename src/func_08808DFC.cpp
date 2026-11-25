/* 0x08808DFC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x930]; int f930; int f934; };
extern "C" int func_08808DFC(S1* p0){ if (p0->f930 != 0) { return p0->f930; } if (p0->f934 != 0) { return p0->f934; } return 0; }
