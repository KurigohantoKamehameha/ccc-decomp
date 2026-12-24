#include "game/status_menu_funcs.h"

extern "C" {
int StatusMenu_GetServantTextId(void *self, int kind, int level)
{
    switch (kind) {
    case 17:
        switch (level) {
        case 0:
            return 0x28;
        case 1:
            return 0x29;
        case 2:
            return 0x2A;
        case 3:
            return 0x2B;
        case 4:
            return 0x2C;
        }
        break;
    case 18:
        switch (level) {
        case 0:
            return 0x2E;
        case 1:
            return 0x2F;
        case 2:
            return 0x30;
        case 3:
            return 0x31;
        case 4:
            return 0x32;
        }
        break;
    case 19:
        switch (level) {
        case 0:
            return 0x34;
        case 1:
            return 0x35;
        case 2:
            return 0x36;
        case 3:
            return 0x37;
        case 4:
            return 0x38;
        }
        break;
    case 20:
        switch (level) {
        case 0:
            return 0x3A;
        case 2:
            return 0x3B;
        case 3:
            return 0x3D;
        case 4:
            return 0x3C;
        }
        break;
    case 38:
        return 0x40;
    }
    return -1;
}
}
