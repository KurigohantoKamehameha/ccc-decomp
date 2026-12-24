extern "C" int BattleAction_IsSkill();

extern "C" int BattleAction_GetSkillSlot(int p0)
{
    int ret = -1;
    int r0 = BattleAction_IsSkill();
    if (r0 != 0) {
        ret = (p0 - 20);
    }
    return ret;
}
