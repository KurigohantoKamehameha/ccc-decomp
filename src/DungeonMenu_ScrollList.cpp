#include "game/dungeon_menu.h"
#include "game/types.h"
#include "game/dungeon_menu_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_menu_globals.h"

extern "C" {
typedef struct LayoutSlot {
    int f0;
    void *mob;
} LayoutSlot;

void DungeonMenu_ScrollList(DungeonMenu *screen, int index)
{
    int part = Mob_FindPart((Script *)(((LayoutSlot *)screen->mob)->mob), D_089BBAC8);
    if (part != -1) {
        Vec4 position;
        position.x = 0.0f;
        position.y = (float)(21 * index);
        position.z = 0.0f;
        Mob_SetPartOffset((Script *)(((LayoutSlot *)screen->mob)->mob), part, &position);
    }
}
}
