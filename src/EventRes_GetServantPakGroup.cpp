#include "game/event_res_funcs.h"

extern "C" {
int EventRes_GetServantPakGroup(EventRes *eventRes, int x)
{
    int r = -1;
    switch (x) {
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
        r = 6;
        break;
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 75:
    case 76:
    case 77:
    case 78:
    case 79:
        r = 7;
        break;
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
        r = 8;
        break;
    }
    return r;
}
}
