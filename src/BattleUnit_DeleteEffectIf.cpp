struct BattleUnit;
extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_DeleteEffectById(int, int);

extern "C" int BattleUnit_DeleteEffectIf(BattleUnit *unit, int p1, int p2)
{
    int result = BattleUnit_CheckCond((int)unit, p2);
    if (result == 0) {
        return result;
    }
    BattleUnit_DeleteEffectById((int)unit, p1);
    return result;
}
