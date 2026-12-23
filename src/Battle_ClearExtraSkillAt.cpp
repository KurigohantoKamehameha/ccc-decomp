struct S1;
struct S1 { char pad0[0x448]; int f448; };
extern "C" void Battle_ClearExtraSkillAt(S1* p0, int p1){ p0->f448 = (p0->f448 & (~(0x1 << p1))); }
