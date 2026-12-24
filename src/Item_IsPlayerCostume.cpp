#include "game/item_funcs.h"

extern "C" int g_PlayerCostumesMale[1];
extern "C" int g_PlayerCostumesFemale[1];

int Item_IsPlayerCostume(int a, int b, int w)
{
    int k = (a << 16) | b;
    if (w == 0) {
        for (unsigned i = 0; i < 4; i++)
            if (g_PlayerCostumesMale[i] == k)
                return 1;
        return 0;
    }
    if (w == 1) {
        for (unsigned i = 0; i < 4; i++)
            if (g_PlayerCostumesFemale[i] == k)
                return 1;
    }
    return 0;
}
