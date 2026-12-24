#include "game/funcs.h"
#include "game/save.h"
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" int Area_GetSaveIndex(int);
extern "C" int Flag_SetFloorObject(int p0, int enabled)
{
    int r0 = Area_GetSaveIndex(g_GameState.area);
    int r1 = Flag_Set((((r0 + r0) + p0) + 4421), enabled);
    return r1;
}
