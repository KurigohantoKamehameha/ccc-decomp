extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int EffectList_GetCount(void*);
extern "C" int EffectLists_GetCount(void){ int r0 = EffectList_GetCount((&D_08AF0CC0)); int r1 = EffectList_GetCount((&D_08AF0CD0)); return (r0 + r1); }
