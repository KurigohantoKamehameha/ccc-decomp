extern "C" char D_08AF0CC0[];
extern "C" char D_08AF0CD0[];
extern "C" int EffectList_Delete(void*, int);
extern "C" void EffectLists_Delete(int p0){ if (p0 == 0) { return; } EffectList_Delete((&D_08AF0CC0), p0); EffectList_Delete((&D_08AF0CD0), p0); return; }
