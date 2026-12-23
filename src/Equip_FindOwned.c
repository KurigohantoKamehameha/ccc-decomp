#include "game/funcs.h"
typedef struct {
    int group;
    int id;
} Entry;

extern int Equip_CountOwnedAll(void);
extern int Equip_GetOwned(int, const Entry **, int *);

int Equip_FindOwned(int group, int id, const Entry **entry, int *quantity)
{
    const Entry *selected = Equip_Find(group, id);
    if (selected == 0) {
        *entry = selected;
        *quantity = 0;
        return 1;
    }

    const Entry *owned = 0;
    int count = 0;
    int length = Equip_CountOwnedAll();
    int index = 0;
    if (index < length) {
        do {
            if (Equip_GetOwned(index, &owned, &count)
                && selected->group == owned->group && selected->id == owned->id) {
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
