#include "game/chara_id_funcs.h"

extern "C" {
void CharaId_GetVsImage(int kind, int *out)
{
    switch (kind) {
    case 0x11:
        *out = 0x1F80012;
        break;
    case 0x12:
        *out = 0x1F8000C;
        break;
    case 0x13:
        *out = 0x1F8000F;
        break;
    case 0x14:
        *out = 0x1F8001E;
        break;
    case 0x26:
        *out = 0x1F8001C;
        break;
    case 0x1E:
        *out = 0x1F80012;
        break;
    default:
        *out = -1;
        break;
    }
}
}
