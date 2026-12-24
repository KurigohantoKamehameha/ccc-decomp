#include "game/mob.h"
#include "game/dungeon_damage.h"
#include "game/dungeon_damage_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
struct Obj {
    char pad[0x50];
    struct DungeonDamageSlot slots[5];
};

void DungeonDamage_Update(void *oArg)
{
    Obj *o = (Obj *)oArg;
    int i;
    for (i = 0; i < 5; i++) {
        if (o->slots[i].delay) {
            o->slots[i].delay--;
            if (o->slots[i].delay != 0)
                continue;
            o->slots[i].flags |= 2;
        }
        if ((o->slots[i].flags & 3) == 3) {
            if (o->slots[i].mob->flags & 2) {
                o->slots[i].flags = 0;
            } else {
                Mob_Update(o->slots[i].mob);
                Mob_UpdateParts((MobLayout *)o->slots[i].mob->layout, 0, 0, 0);
            }
        }
    }
}
}
