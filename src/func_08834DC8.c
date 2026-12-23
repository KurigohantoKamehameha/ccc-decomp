#include "game/battle.h"

typedef struct {
    unsigned char active;
    int counter;
} Slot;

typedef struct {
    char pad00[0x8C0];
    Slot slots[];
} SlotTable;



extern int func_08836730(Battle *, int, int *);

int func_08834DC8(Battle *owner, int action, int *values, int index)
{
    int value = values[index];
    int changed = 1;
    unsigned int slot = index;
    changed = 0;
    if (func_08836730(owner, action, &value)) {
        SlotTable *atable = owner->hud;
        atable->slots[index].active = 1;
        changed = 1;
        atable->slots[index].counter = 0;
    }
    values[slot] = value;
    return changed;
}
