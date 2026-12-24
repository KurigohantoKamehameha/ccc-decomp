#include "game/save.h"
#include "game/sg_funcs.h"
#include "game/chara_ids.h"

extern "C" {
int Sg_GetVoiceGroup(int unused, int kind)
{
    switch (kind) {
    case 0:
        return 2;
    case 1:
        return 3;
    case 2:
        return 0x22;
    case 3:
        return 0xF;
    case 4:
        return 0x24;
    case 5:
        return 0x23;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            return 0x11;
        case CHARA_ARCHER:
            return 0x12;
        case CHARA_CASTER:
            return 0x13;
        case CHARA_GILGAMESH:
            return 0x14;
        }
        break;
    case 7:
        return 0x20;
    case 8:
        return 0x28;
    }
    return -1;
}
}
