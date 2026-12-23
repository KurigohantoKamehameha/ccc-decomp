struct S1;
struct S2;
struct S3;
struct S4;
struct S1 { char pad0[0x28]; int f28; };
struct S2 { int f0; };
struct S3 { int f0; };
struct S4 { int f0; };
extern "C" int ChaData_Text2(int);
extern "C" int ChaData_Text3(int);
extern "C" int ChaData_Text4(int);
extern "C" void Equip_GetSkillTexts(S1* p0, S2* p1, S3* p2, S4* p3){ if (p0 == 0) { return; } int r0 = ChaData_Text2(p0->f28); p1->f0 = r0; int r1 = ChaData_Text3(p0->f28); p2->f0 = r1; int r2 = ChaData_Text4(p0->f28); p3->f0 = r2; return; }
