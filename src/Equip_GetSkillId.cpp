struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" int Equip_GetSkillId(S1* p0){ if (!(p0 != 0)) { return -1; } return p0->f28; }
