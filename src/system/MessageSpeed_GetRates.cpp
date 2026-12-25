extern "C" {
#include "game/save.h"
#include "game/message_speed_funcs.h"

void MessageSpeed_GetRates(int *a, int *b)
{
    int x = 4, y = 2;
    switch (g_Save.config.messageSpeed) {
    case 0:
        x = 8;
        y = 4;
        break;
    case 1:
        x = 4;
        y = 2;
        break;
    case 2:
        x = 2;
        y = 1;
        break;
    case 3:
        x = 0;
        y = 0;
        break;
    }
    if (a)
        *a = x;
    if (b)
        *b = y;
}
}
