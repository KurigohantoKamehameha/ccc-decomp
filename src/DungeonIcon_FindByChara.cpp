#include "game/dungeon_icon_funcs.h"
#include "game/dungeon_icon_globals.h"

struct E {
    int f0, id;
    int value;
    int fC, f10;
};

int DungeonIcon_FindByChara(int id, bool alt)
{
    if (alt) {
        for (unsigned int i = 0; i < 4; i++) {
            E *e = (E *)&g_DungeonIconsEx[i];
            if (e->id == id)
                return e->value;
        }
    } else {
        for (unsigned int i = 0; i < 36; i++) {
            E *e = (E *)&g_DungeonIcons[i];
            if (e->id == id)
                return e->value;
        }
    }
    return 0;
}
