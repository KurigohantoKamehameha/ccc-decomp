extern "C" int BattleUnit_TickAilment(int, int);
extern "C" int BattleUnit_TickSeals(int, int);
extern "C" int BattleUnit_TickStun(int, int);
extern "C" int BattleUnit_TickBuffs(int, int);
extern "C" int BattleUnit_TickEffects(int p0, int p1){ BattleUnit_TickAilment(p0, (p1 & 0xFF)); BattleUnit_TickSeals(p0, (p1 & 0xFF)); BattleUnit_TickStun(p0, (p1 & 0xFF)); int r3 = BattleUnit_TickBuffs(p0, (p1 & 0xFF)); return r3; }
