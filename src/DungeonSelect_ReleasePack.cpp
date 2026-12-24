#include "game/screen_state.h"
#include "game/dungeon_select_funcs.h"
#include "game/pak_funcs.h"

extern "C" char D_089BC9A4[];
extern "C" const ScreenStateFunc D_089BC798;

void DungeonSelect_ReleasePack(int p0)
{
    Pak_Release((int)((&D_089BC9A4)));
    DungeonSelect_SetState((ScreenState *)(p0 + 272), D_089BC798, 0);
}
