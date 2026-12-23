struct S1;
struct S1 { char pad0[0x38C]; int f38C; };
extern "C" int BattleEffectLoader_IsUnitPacksLoaded(S1* p0){  return ((unsigned int)(p0->f38C ^ 0x4) < 1); }
