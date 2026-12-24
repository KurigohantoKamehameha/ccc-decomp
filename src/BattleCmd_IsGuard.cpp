extern "C" int BattleCmd_IsGuard(int p0)
{
    return ((unsigned int)(p0 ^ 3) < 1);
}
