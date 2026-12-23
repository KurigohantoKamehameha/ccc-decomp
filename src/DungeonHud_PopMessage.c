#include "game/dungeon_hud.h"

char *strcpy(char *, const char *);

int DungeonHud_PopMessage(DungeonHud *o)
{
    int k;
    if (o->f269C == 0)
        return 0;
    k = (o->f2694 - o->f269C) & 0x1F;
    strcpy(o->f26B0, o->message[k]);
    o->f2690 = o->messageIds[k];
    o->f26AC = (o->f26AC + 1) & 1;
    o->f26A0 = 90;
    o->f269C--;
    return 1;
}
