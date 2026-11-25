/* 0x08948608 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; int fC; };
extern "C" int func_08900EC0(int);
extern "C" int func_08907910(int);
extern "C" int func_0890B068(int);
extern "C" void func_08948608(S1* p0){ if (!(p0 == 0)) { if (!(p0->f4 == 0)) { func_08900EC0(p0->f4); } if (!(p0->f8 == 0)) { func_08907910(p0->f8); } if (!(p0->fC == 0)) { func_0890B068(p0->fC); } } return; }
