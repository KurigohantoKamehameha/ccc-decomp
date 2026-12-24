#include "game/dungeon_icon_entry_funcs.h"

struct E {
    int id, a;
    char b[4];
    int c, key;

    bool Is(int i, int k) const { return id == i && key == k; }
};

extern "C" {
extern const E g_DungeonIcons[36], g_DungeonIconsEx[4];
}

extern "C" E DungeonIcon_Find(int id, int key, bool alt, unsigned char arg3)
{
    E r;
    DungeonIconEntry_Ctor(&r);
    if (alt) {
        for (unsigned int i = 0; i < 4; i++) {
            const E *e = &g_DungeonIconsEx[i];
            if (e->id == id && e->key == key) {
                r = g_DungeonIconsEx[i];
                break;
            }
        }
    } else {
        for (unsigned int i = 0; i < 36; i++) {
            const E *e = &g_DungeonIcons[i];
            if (e->id == id && e->key == key) {
                r = g_DungeonIcons[i];
                break;
            }
        }
    }
    return r;
}
