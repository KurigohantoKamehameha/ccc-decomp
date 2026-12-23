struct S1;
struct S1 { char pad0[0x14]; int f14; };
extern "C" void GameFlow_CloseLoadState(S1* p0){ if (p0->f14 == 0x3) { return; } if (p0->f14 == 0x4) { return; } p0->f14 = 0x3; return; }
