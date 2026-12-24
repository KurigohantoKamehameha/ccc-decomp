#include "game/status_menu_funcs.h"
#include "game/chara_ids.h"

extern "C" {
int StatusMenu_GetServantTextId(void *self, int kind, int level)
{
    switch (kind) {
    case CHARA_SABER:
        switch (level) {
        case CHARA_MAN:
            return 0x28;
        case CHARA_WOMAN:
            return 0x29;
        case CHARA_RIN:
            return 0x2A;
        case CHARA_RANI:
            return 0x2B;
        case CHARA_SHINJI:
            return 0x2C;
        }
        break;
    case CHARA_ARCHER:
        switch (level) {
        case CHARA_MAN:
            return 0x2E;
        case CHARA_WOMAN:
            return 0x2F;
        case CHARA_RIN:
            return 0x30;
        case CHARA_RANI:
            return 0x31;
        case CHARA_SHINJI:
            return 0x32;
        }
        break;
    case CHARA_CASTER:
        switch (level) {
        case CHARA_MAN:
            return 0x34;
        case CHARA_WOMAN:
            return 0x35;
        case CHARA_RIN:
            return 0x36;
        case CHARA_RANI:
            return 0x37;
        case CHARA_SHINJI:
            return 0x38;
        }
        break;
    case CHARA_GILGAMESH:
        switch (level) {
        case CHARA_MAN:
            return 0x3A;
        case CHARA_RIN:
            return 0x3B;
        case CHARA_RANI:
            return 0x3D;
        case CHARA_SHINJI:
            return 0x3C;
        }
        break;
    case CHARA_ELIZABETH_PARTNER:
        return 0x40;
    }
    return -1;
}
}
