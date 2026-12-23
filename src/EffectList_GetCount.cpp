struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int EffectList_GetCount(S1* p0){ if (p0 == 0) { return 0; } return p0->f8; }
