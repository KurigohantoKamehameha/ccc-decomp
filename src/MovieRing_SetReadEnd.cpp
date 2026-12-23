struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int MovieSync_SetFlag(int, int);
extern "C" int MovieRing_SetReadEnd(S1* p0){ MovieSync_SetFlag(p0->fC, 0x10); return 0; }
