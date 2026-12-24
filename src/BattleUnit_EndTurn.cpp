extern "C" int BattleUnit_ClearTurnEffects(int, int, int, int);

extern "C" int BattleUnit_EndTurn(int unit, int b, int c, int d)
{
    return BattleUnit_ClearTurnEffects(unit, b, c, d);
}
