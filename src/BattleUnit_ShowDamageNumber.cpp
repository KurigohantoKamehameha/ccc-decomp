extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
int BattleUnit_CheckCond(BattleUnit *, int);
void BattleHud_ShowDamage(struct BattleHud *, int, int, int, int, int, int);
void BattleHud_ShowActionHelp(struct BattleHud *, BattleUnit *);
inline bool Busy(int *f) { return (*f & 8) || (*f & 0x10); }
int BattleUnit_ShowDamageNumber(BattleUnit *p, int a, int b, int c, int d)
{
    if (a >= 0 && BattleUnit_CheckCond(p, d)) {
        if (!((p->kind == 0x17 || p->kind == 0x19 || p->kind == 0x16) && p->state == 0x1F)
            && !((p->kind == 0x24 || p->kind == 0x25 || p->kind == 0x26) && p->state == 0x1B)
            && !(p->kind == 0x17 && p->state == 0x1F)
            && !(p->kind == 0x11 && (p->state == 0x1A || p->state == 0x1B))
            && !(p->kind == 0x14 && p->state == 0x19)
            && !(p->kind == 0x27 && p->state == 0x1F)) {
            Battle *battle = Battle_Get();
            if (battle)
                BattleHud_ShowDamage(battle->hud, p->side, p->damageTotal, a, b, c, p->hitFlags);
        }
        Battle *battle = Battle_Get();
        if (battle && !Busy(battle->unitFlags))
            BattleHud_ShowActionHelp(battle->hud, p);
    }
    return 0;
}
}
