extern "C" int BattleUnit_TickAilment(int, int);
extern "C" int BattleUnit_TickSeals(int, int);
extern "C" int BattleUnit_TickStun(int, int);
extern "C" int BattleUnit_TickBuffs(int, int);

extern "C" int BattleUnit_TickEffects(int unit, int p1)
{
    BattleUnit_TickAilment(unit, (p1 & 0xFF));
    BattleUnit_TickSeals(unit, (p1 & 0xFF));
    BattleUnit_TickStun(unit, (p1 & 0xFF));
    int result = BattleUnit_TickBuffs(unit, (p1 & 0xFF));
    return result;
}
