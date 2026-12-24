#include "game/save.h"
#include "game/sg_entry_funcs.h"

extern "C" {
int SgEntry_GetVariant(int id)
{
    switch (id) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        switch (g_Save.chosenServantId) {
        case 17:
            return 8;
        case 18:
            return 9;
        case 19:
            return 10;
        case 20:
            return 11;
        }
        break;
    case 7:
        return 6;
    case 8:
        return 7;
    }
    return 12;
}
}
