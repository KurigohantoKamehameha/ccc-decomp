#include "game/day_result.h"
#include "game/mob.h"
#include "game/day_funcs.h"
#include "game/day_result_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/camera_globals.h"

extern "C" {
typedef struct E {
    int a;
    int b;
} E;

typedef struct T {
    char p[0x2C];
    E e[8];
} T;

extern char D_089BC5BC[], D_089BC5C4[], D_089BC5D4[];

void DayResult_SetNumberDigits(DayResult *dayResult)
{
    char buf[16];
    int n = Day_GetRound();
    int i;
    i = 0;
    if (n >= i) {
        i = n;
        if (7 < i)
            i = 7;
    }
    sprintf(&buf[8], D_089BC5BC, ((T *)g_CameraParams)->e[i].a);
    i = Mob_FindPart(((Mob *)dayResult->mob)->layout, D_089BC5C4);
    if (i != -1) {
        Mob_SetPartFrame(((Mob *)dayResult->mob)->layout, i, 0x134);
        Mob_SetPartImage(((Mob *)dayResult->mob)->layout, i, 0, buf[8] + 0x133FFFE);
    }
    i = Mob_FindPart(((Mob *)dayResult->mob)->layout, D_089BC5D4);
    if (i != -1) {
        Mob_SetPartFrame(((Mob *)dayResult->mob)->layout, i, 0x134);
        Mob_SetPartImage(((Mob *)dayResult->mob)->layout, i, 0, buf[9] + 0x133FFFE);
    }
}
}
