struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; int fC; };
extern "C" int Model_Relocate(int);
extern "C" int Motion_Relocate(int);
extern "C" int UvAnimData_Relocate(int);
extern "C" void EffectModel_Prepare(S1* p0){ if (!(p0 == 0)) { if (!(p0->f4 == 0)) { Model_Relocate(p0->f4); } if (!(p0->f8 == 0)) { Motion_Relocate(p0->f8); } if (!(p0->fC == 0)) { UvAnimData_Relocate(p0->fC); } } return; }
