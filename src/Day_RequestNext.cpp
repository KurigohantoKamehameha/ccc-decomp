#include "game/day_funcs.h"
#include "game/field_funcs.h"

extern "C" {
extern int g_GameState;

void Day_RequestNext(void)
{
    if (Day_GetRound() == 0) {
        Day_Advance();
        do {
        } while (0);
        return;
    }
    if (Day_GetRound() == 8) {
        Field_RequestArea(2, 0);
        do {
        } while (0);
        return;
    }
    *((int *)(((signed char *)(&g_GameState)) + 0xC)) = 6;
    *((int *)(((signed char *)(&g_GameState)) + 4)) = (int)((*((int *)(((signed char *)(&g_GameState)) + 4))) | 0x400);
    Field_RequestArea(0x16, 0);
}
}
