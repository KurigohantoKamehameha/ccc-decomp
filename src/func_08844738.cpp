extern "C" {
#include "game/battle.h"

struct UnitStatus {
    int actor;
    char pad04[0x10];
    int slot, kind;
};

int func_0884BA5C(void);
int func_0884BAA8(void);
int Chara_GetKind(int);
float func_08826FE4(int);

bool func_08844738(UnitStatus *unit)
{
    bool result = true;
    Battle *battle = Battle_Get();
    if (!battle) return true;
    if (func_0884BA5C() && !func_0884BAA8()) return true;
    const unsigned char *enabled = (const unsigned char *)battle + 0x3FC;
    if (enabled[unit->slot]) return true;
    if (unit->slot == 1 && (battle->flags & 0x400)) return true;
    if (Chara_GetKind(unit->actor) == 1 && unit->kind != 47) {
        if (func_08826FE4(unit->actor) <= 30.0f) result = false;
    }
    return result;
}
}
