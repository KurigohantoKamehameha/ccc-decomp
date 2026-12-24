extern "C" int BattleUnit_ClearTurnEffects(int, int, int, int);
extern "C" int BattleUnit_EndTurn(int a, int b, int c, int d)
{
    return BattleUnit_ClearTurnEffects(a, b, c, d);
}
