#include "game/day_funcs.h"
#include "game/field_funcs.h"
#include "game/save.h"

int Day_GetIndexInRound(int chapter)
{
    if (chapter == -1) {
        chapter = g_Save.chapter;
    }

    switch (chapter) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        return chapter;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        return chapter - 10;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        return chapter - 17;
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
        return chapter - 25;
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        return chapter - 34;
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
        return chapter - 41;
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
        return chapter - 48;
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
        return chapter - 56;
    case 63:
        return 0;
    }
    return 0;
}

int Day_GetRound(void)
{
    int chapter = g_Save.chapter;
    switch (chapter) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        return 0;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        return 1;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        return 2;
    case 24:
        return -1;
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
        return 3;
    case 32:
    case 33:
        return -1;
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        return 4;
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
        return 5;
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
        return 6;
    case 55:
        return -1;
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
        return 7;
    case 63:
        return 8;
    }
    return -1;
}

int Day_GetNearestRound(void)
{
    int v = Day_GetRound();
    if (v != -1)
        return v;
    switch (g_Save.chapter) {
    case 0x18:
        return 2;
    case 0x20:
    case 0x21:
        return 3;
    case 0x37:
        return 6;
    }
    return 0;
}

int Day_GetNumberInRound(int arg0)
{
    int var_a0;
    int var_a1;
    var_a0 = arg0;
    var_a1 = var_a0 < 0xA;
    if (var_a0 == (-1)) {
        var_a0 = *((int *)(((signed char *)(&g_Save)) + 0x68));
        ;
    }
    if ((var_a0 < 0xA) == 0) {
        return Day_GetIndexInRound(var_a0) + 1;
    }
    return 0;
}

struct S1 {
    char pad0[0x7C];
    int f7C;
};

struct S2 {
    char pad0[0x4];
    int f4;
    int f8;
};

extern "C" {
extern void func_08806800(int p0)
{
    ((S1 *)&g_Save)->f7C = p0;
    ((S2 *)&g_GameState)->f8 = -1;
    ((S2 *)&g_GameState)->f4 = (((S2 *)&g_GameState)->f4 | 0x200);
}
}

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
