#include "game/dungeon_icon_entry_funcs.h"
#include "game/dungeon_icon_globals.h"

extern "C" DungeonIcon DungeonIcon_Find(int id, int key, bool alt, unsigned char arg3)
{
    DungeonIcon r;
    DungeonIconEntry_Ctor(&r);
    if (alt) {
        for (unsigned int i = 0; i < 4; i++) {
            const DungeonIcon *e = &g_DungeonIconsEx[i];
            if (e->kind == id && (*(int *)&e->flags) == key) {
                r = g_DungeonIconsEx[i];
                break;
            }
        }
    } else {
        for (unsigned int i = 0; i < 36; i++) {
            const DungeonIcon *e = &g_DungeonIcons[i];
            if (e->kind == id && (*(int *)&e->flags) == key) {
                r = g_DungeonIcons[i];
                break;
            }
        }
    }
    return r;
}
