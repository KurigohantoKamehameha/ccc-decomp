struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" void BgField_SetTrapsEnabled(S1* p0, int p1){ if (!((p1 & 0xFF) == 0)) { p0->f4 = (p0->f4 | 0x4); return; } p0->f4 = (p0->f4 & -5); return; }
