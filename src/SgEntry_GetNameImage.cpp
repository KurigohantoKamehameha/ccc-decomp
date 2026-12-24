#include "game/save.h"
#include "game/sg_entry_funcs.h"
#include "game/chara_ids.h"

extern "C" {
int SgEntry_GetNameImage(int id)
{
    switch (id) {
    case 0:
        return 0x2580018;
    case 1:
        return 0x2580016;
    case 2:
        return 0x2580014;
    case 3:
        return 0x258001C;
    case 4:
        return 0x2580006;
    case 5:
        return 0x2580010;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            return 0x2580012;
        case CHARA_ARCHER:
            return 0x2580008;
        case CHARA_CASTER:
            return 0x258001A;
        case CHARA_GILGAMESH:
            return 0x258000A;
        }
        break;
    case 7:
        return 0x258000E;
    case 8:
        return 0x258000C;
    }
    return 0x2580001;
}
}
