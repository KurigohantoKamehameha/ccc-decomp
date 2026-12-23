struct S1;
struct S1 { char pad0[0xDC]; int fDC; };
extern "C" int Battle_BeginPhase7(S1* p0){ p0->fDC = 0x7; return 0x1; }
