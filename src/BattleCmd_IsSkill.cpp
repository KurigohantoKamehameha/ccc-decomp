extern "C" int BattleCmd_IsSkill(int p0)
{
    return (((p0 < 21) ^ 1) & (p0 < 34));
}
