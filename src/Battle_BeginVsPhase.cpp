struct S1;
struct S1 { char pad0[0xDC]; int fDC; };
extern "C" int Battle_BeginVsPhase(S1* p0){ int ret = 0x1; p0->fDC = 0x1; return ret; }
