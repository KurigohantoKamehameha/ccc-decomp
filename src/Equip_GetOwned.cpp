#include "game/equip_funcs.h"

struct S1 {
    int value;
};

int Equip_GetOwned(int p0, const EquipParam **equipParam, int count)
{
    S1 *p1 = (S1 *)equipParam;
    int result = (int)Equip_GetOwnedAt(p0, (int *)count);
    if (result == 0) {
        return 0;
    }
    p1->value = result;
    return 1;
}
