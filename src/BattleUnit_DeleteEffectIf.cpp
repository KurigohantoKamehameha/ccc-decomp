extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_DeleteEffectById(int, int);

extern "C" int BattleUnit_DeleteEffectIf(int unit, int p1, int p2)
{
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return result;
    }
    BattleUnit_DeleteEffectById(unit, p1);
    return result;
}
