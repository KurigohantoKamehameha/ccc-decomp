extern "C" char g_FieldEffectList[];
extern "C" char g_BattleEffectList[];
extern "C" int EffectList_GetCount(void *);

extern "C" int EffectLists_GetCount(int arg0, int arg1)
{
    int r0 = EffectList_GetCount((&g_FieldEffectList));
    int r1 = EffectList_GetCount((&g_BattleEffectList));
    return (r0 + r1);
}
