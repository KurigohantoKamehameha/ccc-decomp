struct S1;
struct S1 { int f0; int f4; };
extern "C" int Equip_IsNotEquipped();
extern "C" int Equip_SetSlot0(int, int);
extern "C" int Equip_TrySetSlot0(S1* p0){ int r0 = Equip_IsNotEquipped(); if (r0 == 0) { return 0; } int r1 = Equip_SetSlot0(p0->f0, p0->f4); return r1; }
