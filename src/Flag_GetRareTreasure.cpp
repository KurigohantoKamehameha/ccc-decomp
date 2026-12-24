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

int Flag_GetRareTreasure(int id)
{
    if (id == -1)
        return 0;
    return Flag_Get(Area_GetSaveIndex(g_GameState.area) * 10 + id + 0x8E9);
}
}
