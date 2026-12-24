extern "C" int BattleAction_IsSkill(int p0)
{
    return (((p0 < 20) ^ 1) & (p0 < 31));
}
