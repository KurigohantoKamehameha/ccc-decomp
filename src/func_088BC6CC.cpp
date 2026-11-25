/* 0x088BC6CC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S3;
struct S4;
struct S1 { char pad0[0x28]; int f28; };
struct S2 { int f0; };
struct S3 { int f0; };
struct S4 { int f0; };
extern "C" int func_08824F18(int);
extern "C" int func_08824F80(int);
extern "C" int func_08824FE8(int);
extern "C" void func_088BC6CC(S1* p0, S2* p1, S3* p2, S4* p3){ if (p0 == 0) { return; } int r0 = func_08824F18(p0->f28); p1->f0 = r0; int r1 = func_08824F80(p0->f28); p2->f0 = r1; int r2 = func_08824FE8(p0->f28); p3->f0 = r2; return; }
