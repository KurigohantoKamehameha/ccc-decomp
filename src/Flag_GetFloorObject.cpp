#include "game/funcs.h"
#include "game/save.h"
extern "C" int Area_GetSaveIndex(int);

extern "C" int Flag_GetFloorObject(int p0)
{
    int r0 = Area_GetSaveIndex(g_GameState.area);
    int r1 = Flag_Get((((r0 + r0) + p0) + 4421));
    return r1;
}
