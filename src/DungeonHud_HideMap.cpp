#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/dungeon_hud_globals.h"

struct S2;
struct S3;
struct S4;

struct S2 {
    char pad0[0x4];
    S3 *layout;
};

struct S3 {
    char pad0[0x88];
    S4 *parts;
};

struct S4 {
    char pad0[0x14A0];
    int mapPartFlags;
};

void DungeonHud_HideMap(void)
{
    if (g_DungeonHud == 0) {
        return;
    }
    g_DungeonHud->flags = (g_DungeonHud->flags | 0x2);
    if ((g_DungeonHud->flags & 0x8) != 0) {
        return;
    }
    ((S2 *)g_DungeonHud->statusMob)->layout->parts->mapPartFlags =
        (((S2 *)g_DungeonHud->statusMob)->layout->parts->mapPartFlags | 0x4);
    return;
}
