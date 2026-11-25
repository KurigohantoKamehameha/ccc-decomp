/* 0x08811434 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; char pad8[0x278]; int f280; };
extern "C" int func_08810F3C(S1*, int);
extern "C" int func_08811498(S1*);
extern "C" int func_088114E8(S1*);
extern "C" void func_08811434(S1* p0){ if (!((p0->f280 & 0x10) == 0)) { if (!(p0->f4 == 0)) { func_08810F3C(p0, p0->f4); func_08811498(p0); func_088114E8(p0); } p0->f280 = (p0->f280 & -17); } return; }
