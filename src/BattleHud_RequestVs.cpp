extern "C" int BattleEffect_RequestVs(int, int, int, int);

extern "C" int BattleHud_RequestVs(int a, int b, int c, int d)
{
    return BattleEffect_RequestVs(a, b, c, d);
}
