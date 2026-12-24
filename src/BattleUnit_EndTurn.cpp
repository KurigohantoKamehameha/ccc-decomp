struct BattleUnit;
extern "C" int BattleUnit_ClearTurnEffects(int, int, int, int);

extern "C" void BattleUnit_EndTurn(BattleUnit *unit, int b, int c, int d)
{
    BattleUnit_ClearTurnEffects((int)unit, b, c, d);
}
