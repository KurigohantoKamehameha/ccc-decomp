struct S1;
struct S1 { char pad0[0xC]; int fC; int f10; int f14; };
extern "C" int MovieTime_ClearRing(S1* p0){ p0->fC = 0; p0->f10 = 0; p0->f14 = 0; return 0; }
