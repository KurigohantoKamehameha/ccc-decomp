#include "game/screen_state.h"
#include "game/dungeon_select.h"
#include "game/dungeon_select_funcs.h"
#include "game/pak_funcs.h"

extern "C" char D_089BC8C8[1];
extern "C" const ScreenStateFunc DungeonSelect_LoadAssets_method;

void DungeonSelect_LoadPack(DungeonSelect *dungeonSelect)
{
    switch (dungeonSelect->step) {
    case 0:
        Pak_Request(D_089BC8C8, 0, -1, 0, 0);
        DungeonSelect_SetPhase((DungeonSelect *)dungeonSelect->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_LoadAssets_method, false);
        break;
    }
}
