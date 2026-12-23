extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
int func_08866618(BattleUnit *, int);
void func_088570F4(struct BattleHud *, int, int, int, int, int, int);
void func_08857C98(struct BattleHud *, BattleUnit *);
inline bool Busy(int *f) { return (*f & 8) || (*f & 0x10); }
int func_08869624(BattleUnit *p, int a, int b, int c, int d)
{
    if (a >= 0 && func_08866618(p, d)) {
        if (!((p->kind == 0x17 || p->kind == 0x19 || p->kind == 0x16) && p->state == 0x1F)
            && !((p->kind == 0x24 || p->kind == 0x25 || p->kind == 0x26) && p->state == 0x1B)
            && !(p->kind == 0x17 && p->state == 0x1F)
            && !(p->kind == 0x11 && (p->state == 0x1A || p->state == 0x1B))
            && !(p->kind == 0x14 && p->state == 0x19)
            && !(p->kind == 0x27 && p->state == 0x1F)) {
            Battle *battle = Battle_Get();
            if (battle)
                func_088570F4(battle->hud, p->side, p->f1250, a, b, c, p->f1254);
        }
        Battle *battle = Battle_Get();
        if (battle && !Busy(battle->f330))
            func_08857C98(battle->hud, p);
    }
    return 0;
}
}
