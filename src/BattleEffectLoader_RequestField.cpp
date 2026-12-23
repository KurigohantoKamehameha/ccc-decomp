struct S1;
struct S1 { char pad0[0x390]; int f390; };
extern "C" int FieldMap_RequestPak(int, int, int);
extern "C" void BattleEffectLoader_RequestField(S1* p0, int p1){ if (p0->f390 == 0) { return; } FieldMap_RequestPak(p0->f390, p1, p1); return; }
