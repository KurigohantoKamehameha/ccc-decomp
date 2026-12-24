#include "game/save.h"
#include "game/sg_entry_funcs.h"

extern "C" {
extern const int g_SgLevelFlags0[3], g_SgLevelFlags1[3], g_SgLevelFlags2[3], g_SgLevelFlags3[3], g_SgLevelFlags4[3],
    g_SgLevelFlags5[3], g_SgLevelFlags6[3], g_SgLevelFlags7[3], g_SgLevelFlags8[3], g_SgLevelFlags9[3],
    g_SgLevelFlags10[3], g_SgLevelFlags11[3];

const int *SgEntry_GetLevelFlags(int id)
{
    const int *none = 0;
    switch (id) {
    case 0:
        return g_SgLevelFlags0;
    case 1:
        return g_SgLevelFlags1;
    case 2:
        return g_SgLevelFlags2;
    case 3:
        return g_SgLevelFlags3;
    case 4:
        return g_SgLevelFlags4;
    case 5:
        return g_SgLevelFlags5;
    case 6:
        switch (g_Save.chosenServantId) {
        case 17:
            return g_SgLevelFlags8;
        case 18:
            return g_SgLevelFlags9;
        case 19:
            return g_SgLevelFlags10;
        case 20:
            return g_SgLevelFlags11;
        }
        break;
    case 7:
        return g_SgLevelFlags6;
    case 8:
        none = g_SgLevelFlags7;
        break;
    }
    return none;
}
}
