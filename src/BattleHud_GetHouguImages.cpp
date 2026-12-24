#include "game/battle_hud_funcs.h"

extern "C" {
extern const char s_name_02[1];

void BattleHud_GetHouguImages(int index, int unused, int kind, int action, int *first, int *second, int *third, const char **label)
{
    *first = -1;
    *third = -1;
    *second = -1;
    if (index >= 0) {
        switch (kind) {
        case 6:
            *first = 0x1f80026;
            *third = 0x1f80031;
            *second = 0x1f80010;
            break;
        case 9:
            *first = 0x1f80025;
            *third = 0x1f80030;
            *second = 0x1f80010;
            break;
        case 12:
            *first = 0x1f8002b;
            *third = 0x1f80032;
            *second = 0x1f8001f;
            break;
        case 15:
            *first = 0x1f80020;
            *third = 0x1f8002c;
            *second = 0x1f8001b;
            break;
        case 7:
            *first = 0x1f80029;
            *third = -1;
            *second = 0x1f8001d;
            break;
        case 18:
            *first = 0x1f80021;
            *third = -1;
            *second = 0x1f80010;
            break;
        case 27:
            *first = 0x1f8002a;
            *third = -1;
            *second = 0x1f80028;
            break;
        }
    } else {
        switch (action) {
        case 80:
            *third = 0x1f8002f;
            *second = 0x1f80024;
            *label = s_name_02;
            break;
        case 72:
            *second = 0x1f8000e;
            *label = s_name_02;
            break;
        case 102:
        case 103:
            *second = 0x1f80027;
            *label = s_name_02;
            break;
        case 84:
            *third = 0x1f8002e;
            *second = 0x1f80023;
            *label = s_name_02;
            break;
        case 94:
            *third = 0x1f8002d;
            *second = 0x1f80022;
            *label = s_name_02;
            break;
        case 76:
            *second = 0x1f80010;
            *label = s_name_02;
            break;
        case 118:
        case 121:
        case 124:
        case 127:
            *second = 0x1f80033;
            *label = s_name_02;
            break;
        }
    }
}
}
