extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
int BattleUnit_CheckCond(BattleUnit *, int);
void BattleHud_ShowDamage(struct BattleHud *, int, int, int, int, int, int);
void BattleHud_ShowActionHelp(struct BattleHud *, BattleUnit *);
inline bool Busy(int *f) { return (*f & 8) || (*f & 0x10); }
int BattleUnit_ShowDamageNumber(BattleUnit *unit, int a, int b, int c, int d)
{
    if (a >= 0 && BattleUnit_CheckCond(unit, d)) {
        if (!((unit->kind == 0x17 || unit->kind == 0x19 || unit->kind == 0x16) && unit->state == 0x1F)
            && !((unit->kind == 0x24 || unit->kind == 0x25 || unit->kind == 0x26) && unit->state == 0x1B)
            && !(unit->kind == 0x17 && unit->state == 0x1F)
            && !(unit->kind == 0x11 && (unit->state == 0x1A || unit->state == 0x1B))
            && !(unit->kind == 0x14 && unit->state == 0x19)
            && !(unit->kind == 0x27 && unit->state == 0x1F)) {
            Battle *battle = Battle_Get();
            if (battle)
                BattleHud_ShowDamage(battle->hud, unit->side, unit->damageTotal, a, b, c, unit->hitFlags);
        }
        Battle *battle = Battle_Get();
        if (battle && !Busy(battle->unitFlags))
            BattleHud_ShowActionHelp(battle->hud, unit);
    }
    return 0;
}
}
