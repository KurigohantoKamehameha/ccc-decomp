#include "game/chara_id_funcs.h"

extern "C" {
int CharaId_GetClass(int kind)
{
    switch (kind) {
    case 0x11:
    case 0x1E:
        return 0;
    case 0x12:
        return 1;
    case 0x13:
        return 6;
    case 0x14:
        return 0x23;
    case 0x15:
        return 2;
    case 0x16:
        return 3;
    case 0x17:
        return 5;
    case 0x18:
        return 1;
    case 0x19:
        return 6;
    case 0x1B:
        return 2;
    case 0x1C:
        return 4;
    case 0x1D:
        return 3;
    case 0x22:
        return 0x20;
    case 0x23:
        return 0x20;
    case 0x20:
        return 0x21;
    case 0x27:
        return 0x21;
    case 0x24:
        return 2;
    case 0x28:
        return 8;
    case 0x25:
        return 3;
    }
    return -1;
}
}
