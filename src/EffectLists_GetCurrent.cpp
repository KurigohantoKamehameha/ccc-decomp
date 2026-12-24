extern "C" char g_FieldEffectList[];
extern "C" char g_BattleEffectList[];
extern "C" int EffectSystem_IsBattle();

extern "C" void *EffectLists_GetCurrent(void)
{
    int r0 = EffectSystem_IsBattle();
    if (!(r0 == 0)) {
        return (&g_BattleEffectList);
    }
    return (&g_FieldEffectList);
}
