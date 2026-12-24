#include "game/types.h"
#include "game/battle_hud_funcs.h"

extern "C" {
typedef union PackedColor
{
    Color channels;
    unsigned int value;
} PackedColor;

unsigned int BattleHud_GetCmdColor(void *context, int index, int alpha)
{
    PackedColor color;
    color.channels.r = 255;
    color.channels.g = 255;
    color.channels.b = 255;
    color.channels.a = alpha;
    switch (index) {
    case 0:
        color.channels.r = 41;
        color.channels.g = 41;
        color.channels.b = 41;
        break;
    case 1:
        color.channels.r = 6;
        color.channels.b = 172;
        break;
    case 2:
        color.channels.r = 186;
        color.channels.g = 22;
        color.channels.b = 0;
        break;
    case 3:
        color.channels.g = 159;
        color.channels.b = 31;
        break;
    case 4:
        color.channels.r = 41;
        color.channels.g = 41;
        color.channels.b = 41;
        break;
    case 5:
        color.channels.r = 105;
        color.channels.g = 105;
        color.channels.b = 105;
        break;
    case 6:
        color.channels.r = 183;
        color.channels.g = 0;
        color.channels.b = 253;
        break;
    case 7:
        color.channels.r = 253;
        color.channels.g = 217;
        color.channels.b = 0;
        break;
    case 8:
        color.channels.r = 41;
        color.channels.g = 41;
        color.channels.b = 41;
        break;
    }
    return color.value;
}
}
