#include "game/save.h"
#include "game/sg_entry_funcs.h"
#include "game/chara_ids.h"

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
        case CHARA_SABER:
            return 8;
        case CHARA_ARCHER:
            return 9;
        case CHARA_CASTER:
            return 10;
        case CHARA_GILGAMESH:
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
