#include "game/battle_unit.h"

extern int Chara_GetKind(void *);
extern int func_08821E40(int);
int func_0884BDEC(BattleUnit *unit)
{
    if (!unit) {
        return 0;
    }
    int type = Chara_GetKind(unit->actor);
    int kind = unit->kind;
    unsigned char result = 0;
    if (type == 1 && !func_08821E40(kind)) {
        result = 1;
    }
    return result & 0xFF;
}
