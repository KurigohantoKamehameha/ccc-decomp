extern "C" int BattleEffect_RequestVs();

extern "C" int BattleHud_RequestVs(void)
{
    return BattleEffect_RequestVs();
}
