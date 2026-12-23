extern "C" char D_08AF0CC0[1];
extern "C" char D_08AF0CD0[1];
extern "C" void EffectList_Update(void *, float);
extern "C" void EffectLists_Update(float v){ EffectList_Update(D_08AF0CC0, v); EffectList_Update(D_08AF0CD0, v); }
