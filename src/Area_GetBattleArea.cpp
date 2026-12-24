#include "game/area_funcs.h"
#include "game/var_funcs.h"
#include "game/story_vars.h"

extern "C" {
int Area_GetBattleArea(int p0)
{
    int res = -1;
    switch (p0) {
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x3E7:
        res = 0x82;
        break;
    case 0x46:
    case 0x4F:
        res = 0x8B;
        break;
    case 0x3F:
    case 0x5D:
    case 0x5E:
    case 0x5F:
        res = 0x83;
        break;
    case 0x40:
    case 0x60:
    case 0x61:
    case 0x62:
        res = 0x84;
        break;
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x7A:
        res = 0x85;
        break;
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x74:
    case 0x7C:
        res = 0x86;
        break;
    case 0x384:
        res = 0x86;
        break;
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x7B:
        res = 0x87;
        break;
    case 0x6E:
        res = 0x89;
        break;
    case 0x70:
        res = 0x8A;
        break;
    case 0x96:
        res = 0x96;
        break;
    case 0x97:
        res = 0x97;
        break;
    case 0x98:
        res = 0x98;
        break;
    case 0x99:
        res = 0x99;
        break;
    case 0x9A:
        res = 0x9A;
        break;
    case 0x9B:
        res = 0x9B;
        break;
    case 0x9C:
        res = 0x9C;
        break;
    case 0x9D:
        res = 0x9D;
        break;
    case 0xA2:
        res = 0xA2;
        break;
    case 0x385:
        res = 0x9A;
        break;
    case 0x88:
        res = 0x88;
        break;
    case 0xB4:
    case 0xB5:
    case 0xB6:
    case 0xB7:
    case 0xB8:
    case 0xB9:
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
    case 0xBE:
    case 0xBF:
    case 0xC0:
    case 0xC1:
    case 0xC2:
    case 0xC3:
    case 0xC4:
    case 0xC5:
    case 0xC6:
    case 0xC7:
    case 0xC8:
    case 0xC9:
    case 0xCA:
    case 0xCB:
    case 0xCC:
    case 0xCD:
    case 0xCE:
    case 0xCF:
    case 0xD0:
    case 0xD1:
        res = 0x8C;
        break;
    case 0x45:
        if (Var_Get(VAR_SERVANT_ID) == 0x11) {
            res = 0x9E;
        } else if (Var_Get(VAR_SERVANT_ID) == 0x12) {
            res = 0x9F;
        } else if (Var_Get(VAR_SERVANT_ID) == 0x13) {
            res = 0xA0;
        } else if (Var_Get(VAR_SERVANT_ID) == 0x14) {
            res = 0xA1;
        }
        break;
    }
    return res;
}
}
