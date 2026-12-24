#include "game/area_funcs.h"
#include "game/flag_funcs.h"

extern "C" {
typedef struct G2 {
    int a;
    unsigned int f;
    char p8[0x1C - 8];
    int area;
} G2;

extern G2 g_GameState;

int Flag_GetDoor(int id)
{
    if (g_GameState.area != 0x6E)
        id = Area_GetFloor(g_GameState.area) * 10 + id + 0x12D6;
    else
        id += 0x13EA;
    return Flag_Get(id);
}
}
