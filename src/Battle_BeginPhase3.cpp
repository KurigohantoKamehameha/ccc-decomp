struct S1;
struct S1 { char pad0[0xDC]; int fDC; };
extern "C" int Battle_BeginPhase3(S1* p0){ int ret = 0x0; p0->fDC = 0x3; return ret; }
