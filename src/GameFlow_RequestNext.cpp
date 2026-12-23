struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" void GameFlow_RequestNext(S1* p0){ if (p0->f4 == 0x3) { return; } if (p0->f4 == 0x4) { return; } p0->f4 = 0x3; return; }
