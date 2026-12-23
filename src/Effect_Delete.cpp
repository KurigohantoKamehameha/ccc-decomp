struct S1;
struct S1 { char pad0[0xDC]; int fDC; int fE0; int fE4; int fE8; int fEC; int fF0; short fF4; short fF6; };
extern "C" int EffectLists_Delete();
extern "C" int Effect_Delete(S1* p0){ if (!(p0 == 0)) { p0->fDC = 0; p0->fE0 = 0; p0->fE4 = 0; p0->fE8 = 0; p0->fEC = 0; p0->fF0 = 0; p0->fF4 = 0; p0->fF6 = 0; } int r0 = EffectLists_Delete(); return r0; }
