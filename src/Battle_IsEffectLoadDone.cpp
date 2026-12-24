extern "C" int BattleEffect_IsUnitPacksLoaded();

extern "C" int Battle_IsEffectLoadDone(void)
{
    return BattleEffect_IsUnitPacksLoaded();
}
