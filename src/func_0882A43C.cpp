/* 0x0882A43C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x344]; int f344; int f348; int f34C; char pad350[0x5EC]; S2* f93C; };
struct S2 { int f0[1]; };
extern "C" int func_0893A894(void*, int, S2*);
extern "C" int func_0882A4A4(S1*);
extern "C" int func_0882A538(S1*);
extern "C" int func_0882A5C8(S1*);
extern "C" int func_0882A43C(S1* p0, int p1){ p0->f34C = p1; p0->f344 = (p0->f344 & -2); func_0893A894(((char*)p0 + 608), p0->f93C->f0[p0->f348], p0->f93C); func_0882A4A4(p0); func_0882A538(p0); int r3 = func_0882A5C8(p0); return r3; }
