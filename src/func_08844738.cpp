extern "C" {
#include "game/battle.h"
#include "game/battle_unit.h"
int func_0884BA5C(void);
int func_0884BAA8(void);
int Chara_GetKind(int);
float Chara_GetHpPercent(int);

bool func_08844738(BattleUnit *unit)
{
    bool result = true;
    Battle *battle = Battle_Get();
    if (!battle) return true;
    if (func_0884BA5C() && !func_0884BAA8()) return true;
    const unsigned char *enabled = (const unsigned char *)battle + 0x3FC;
    if (enabled[unit->side]) return true;
    if (unit->side == 1 && (battle->flags & 0x400)) return true;
    if (Chara_GetKind(((int)unit->actor)) == 1 && unit->kind != 47) {
        if (Chara_GetHpPercent(((int)unit->actor)) <= 30.0f) result = false;
    }
    return result;
}
}
