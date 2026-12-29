#include "game/hud_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct Mob Mob;

typedef struct Lay {
    int f0;
    Mob *mob;
} Lay;

typedef struct Hud {
    char pad[0x48];
    Lay *lay;
} Hud;

void Hud_SetRemainingDigits(Beginning *beginning, int n)
{
    int digits[10] = {
        0x10B0031, 0x10B0032, 0x10B0033, 0x10B0034, 0x10B0035, 0x10B0036, 0x10B0037, 0x10B0038, 0x10B0039, 0x10B003A};
    char buf[0x20];
    int p;
    sprintf(buf, "%03d", n);
    p = Mob_FindPart((Script *)(((Hud *)beginning)->lay->mob), "rem_no00");
    if (p != -1)
        Mob_SetPartImage((Script *)(((Hud *)beginning)->lay->mob), p, 0, digits[buf[0] - '0']);
    p = Mob_FindPart((Script *)(((Hud *)beginning)->lay->mob), "rem_no01");
    if (p != -1)
        Mob_SetPartImage((Script *)(((Hud *)beginning)->lay->mob), p, 0, digits[buf[1] - '0']);
    p = Mob_FindPart((Script *)(((Hud *)beginning)->lay->mob), "rem_no02");
    if (p != -1)
        Mob_SetPartImage((Script *)(((Hud *)beginning)->lay->mob), p, 0, digits[buf[2] - '0']);
}
}
