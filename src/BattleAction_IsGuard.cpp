extern "C" int BattleAction_IsGuard(int p0)
{
    return (((p0 < 15) ^ 1) & (p0 < 18));
}
