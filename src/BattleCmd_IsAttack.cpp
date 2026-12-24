extern "C" int BattleCmd_IsAttack(int p0)
{
    return ((unsigned int)(p0 ^ 1) < 1);
}
