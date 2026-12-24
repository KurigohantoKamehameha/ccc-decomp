#include "game/item_param.h"
#include "game/equip_funcs.h"

extern "C" {
int Equip_FindOwned(int group, int id, const EquipParam **entry, int *quantity)
{
    const EquipParam *selected = (const EquipParam *)Equip_Find(group, id);
    if (selected == 0) {
        *entry = selected;
        *quantity = 0;
        return 1;
    }

    const EquipParam *owned = 0;
    int count = 0;
    int length = Equip_CountOwnedAll();
    int index = 0;
    if (index < length) {
        do {
            if (Equip_GetOwned(index, &owned, (int)&count) && selected->category == owned->category &&
                selected->id == owned->id) {
                *entry = owned;
                *quantity = count;
                return 1;
            }
            ++index;
        } while (index < length);
    }

    *entry = selected;
    *quantity = 0;
    return 1;
}
}
