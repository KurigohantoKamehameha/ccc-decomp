extern "C" {

#include "game/save.h"
#include "game/pad.h"
#include "game/dungeon_hud.h"
#include "game/game_flags.h"

struct Model {
    int f0;
    int handle;
};

struct MapData {
    char pad0[0x14A0];
    unsigned int flags;
};

struct Map {
    char pad0[0x88];
    MapData *data;
};

struct Holder {
    int f0;
    Map *map;
};

extern DungeonHud *g_DungeonHud;

bool Event_IsActive();
void Mob_Update(Model *m);
void DungeonLog_Update(DungeonHud *h);
void DungeonHud_UpdateMessage(DungeonHud *h);
void DungeonHud_UpdateGauges(DungeonHud *h);
void Mob_UpdateParts(int handle, int a, int b, int c);

static inline bool Pad_NoPress()
{
    return g_Pad.btn[0].pressed == 0;
}

void DungeonHud_Update(DungeonHud *dungeonHud)
{
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) == 0)
        return;
    if ((dungeonHud->flags & 1) == 0 || (dungeonHud->flags & 0x20) != 0)
        return;
    if (g_GameState.pauseMode == 0) {
        if (!Event_IsActive() && Pad_NoPress()) {
            dungeonHud->flags ^= 8;
            ((Holder *)((Model *)g_DungeonHud->statusMob))->map->data->flags ^= 4;
        }
        Mob_Update(((Model *)dungeonHud->logMob));
        DungeonLog_Update(dungeonHud);
        DungeonHud_UpdateMessage(dungeonHud);
    }
    if ((dungeonHud->flags & 4) == 0) {
        Mob_Update(((Model *)dungeonHud->statusMob));
        DungeonHud_UpdateGauges(dungeonHud);
        Mob_UpdateParts(((Model *)dungeonHud->statusMob)->handle, 0, 0, 0);
    }
    Mob_UpdateParts(((Model *)dungeonHud->logMob)->handle, 0, 0, 0);
}
}
