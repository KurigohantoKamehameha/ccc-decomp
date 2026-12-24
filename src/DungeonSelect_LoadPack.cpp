#include "game/screen_state.h"
#include "game/dungeon_select.h"

extern "C" char D_089BC8C8[1];
extern "C" struct MethodPtr DungeonSelect_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void DungeonSelect_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void DungeonSelect_SetState(void *, const struct MethodPtr *, bool);

extern "C" void DungeonSelect_LoadPack(DungeonSelect *dungeonSelect)
{
    switch (dungeonSelect->step) {
    case 0:
        Pak_Request(D_089BC8C8, 0, -1, 0, 0);
        DungeonSelect_SetPhase(dungeonSelect->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            DungeonSelect_SetState(dungeonSelect->state, &DungeonSelect_LoadAssets_method, false);
        break;
    }
}
