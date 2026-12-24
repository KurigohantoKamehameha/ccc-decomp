struct BattleUnit;
#ifdef __cplusplus
extern "C" {
#endif
int BattleUnit_GetAtkId();

int BattleUnit_HasAtk(BattleUnit *battleUnit, int arg1)
{
    int var_s0;

    var_s0 = 0;
    if (BattleUnit_GetAtkId() != -1) {
        var_s0 = 1;
    }
    return var_s0;
}

#ifdef __cplusplus
}
#endif
