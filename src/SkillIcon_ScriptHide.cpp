struct S1;
struct S1 { char pad0[0xC8]; int fC8; };
extern "C" void SkillIcon_ScriptHide(S1* p0){ p0->fC8 = ((p0->fC8 & -9) | 0x10); }
