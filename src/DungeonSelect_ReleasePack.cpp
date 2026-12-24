#include "game/dungeon_select_funcs.h"
#include "game/pak_funcs.h"

extern "C" char D_089BC9A4[];
extern "C" char D_089BC798[];
extern "C" int DungeonSelect_SetState(int, void *, int);

int DungeonSelect_ReleasePack(int p0)
{
    Pak_Release((int)((&D_089BC9A4)));
    int r1 = DungeonSelect_SetState((p0 + 272), (&D_089BC798), 0);
    return r1;
}
