extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int EffectSystem_IsBattle();
extern "C" void* EffectLists_GetCurrent(void){ int r0 = EffectSystem_IsBattle(); if (!(r0 == 0)) { return (&D_08AF0CD0); } return (&D_08AF0CC0); }
