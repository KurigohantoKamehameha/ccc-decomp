extern "C" {
#include "game/save.h"
#include "game/message_speed_funcs.h"

void MessageSpeed_GetRates(int *outFirst, int *outSecond)
{
    int first = 4, second = 2;
    switch (g_Save.config.messageSpeed) {
    case 0:
        first = 8;
        second = 4;
        break;
    case 1:
        first = 4;
        second = 2;
        break;
    case 2:
        first = 2;
        second = 1;
        break;
    case 3:
        first = 0;
        second = 0;
        break;
    }
    if (outFirst)
        *outFirst = first;
    if (outSecond)
        *outSecond = second;
}
}
