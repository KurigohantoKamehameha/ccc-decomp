/* 0x08813128 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" int func_088E1B68(int);
extern "C" void func_08813128(S1* p0){ if (!(p0->f4 == 0)) { func_088E1B68(p0->f4); p0->f4 = 0; } p0->f8 = 0; return; }
