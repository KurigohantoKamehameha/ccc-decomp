extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_DeleteEffectById(int, int);
extern "C" int BattleUnit_DeleteEffectIf(int p0, int p1, int p2)
{
    int result = BattleUnit_CheckCond(p0, p2);
    if (result == 0) {
        return result;
    }
    BattleUnit_DeleteEffectById(p0, p1);
    return result;
}
