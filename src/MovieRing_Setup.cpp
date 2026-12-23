struct S1;
struct S1 { char pad0[0x8]; int f8; int fC; };
extern "C" int MovieRing_Setup(S1* p0, int p1, int p2){ p0->f8 = p1; p0->fC = p2; return 0; }
