extern "C" char g_FieldEffectList[1];
extern "C" char g_BattleEffectList[1];
extern "C" void EffectList_Update(void *, float);

extern "C" void EffectLists_Update(float v)
{
    EffectList_Update(g_FieldEffectList, v);
    EffectList_Update(g_BattleEffectList, v);
}
