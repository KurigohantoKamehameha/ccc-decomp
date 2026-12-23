struct S1;
struct S1 { char pad0[0xA8]; int fA8; int fAC; int fB0; };
extern "C" void DayResult_SetState(S1* p0, int p1){ p0->fA8 = p1; p0->fB0 = 0; p0->fAC = 0; }
