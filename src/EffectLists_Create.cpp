extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int EffectList_Create(void*, int);
extern "C" int EffectLists_Create(int p0){ if (!(p0 == 0)) { int r1 = EffectList_Create((&D_08AF0CD0), 0x40); return r1; } int r0 = EffectList_Create((&D_08AF0CC0), 0x40); return r0; }
