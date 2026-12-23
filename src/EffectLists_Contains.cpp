extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int EffectSystem_IsBattle();
extern "C" int EffectList_Contains(void*, int);
extern "C" int EffectLists_Contains(int p0){ if (!(p0 == 0)) { int r0 = EffectSystem_IsBattle(); if (!(r0 == 0)) { int r2 = EffectList_Contains((&D_08AF0CD0), p0); if (!(r2 != 0)) { int r3 = EffectList_Contains((&D_08AF0CC0), p0); return r3; } return 0x1; } int r1 = EffectList_Contains((&D_08AF0CC0), p0); return r1; } return 0; }
