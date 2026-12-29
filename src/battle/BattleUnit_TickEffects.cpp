struct BattleUnit;
extern "C" int BattleUnit_TickAilment(int, int);
extern "C" void BattleUnit_TickSeals(int, unsigned char);
extern "C" void BattleUnit_TickStun(int, unsigned char);
extern "C" int BattleUnit_TickBuffs(int, int);

extern "C" void BattleUnit_TickEffects(BattleUnit *unit, int p1)
{
    BattleUnit_TickAilment((int)unit, (p1 & 0xFF));
    BattleUnit_TickSeals((int)unit, (p1 & 0xFF));
    BattleUnit_TickStun((int)unit, (p1 & 0xFF));
    BattleUnit_TickBuffs((int)unit, (p1 & 0xFF));
}
