extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int EffectList_DrawFront(void*);
extern "C" int EffectLists_DrawFront(int p0){ if (!(p0 == 0)) { int r1 = EffectList_DrawFront((&D_08AF0CD0)); return r1; } int r0 = EffectList_DrawFront((&D_08AF0CC0)); return r0; }
