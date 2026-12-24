#include "game/dungeon_hud.h"

extern "C" {
char *strcpy(char *, const char *);

int DungeonHud_PopMessage(DungeonHud *o)
{
    int k;
    if (o->messageCount == 0)
        return 0;
    k = (o->messageWrite - o->messageCount) & 0x1F;
    strcpy(o->currentMessage, o->message[k]);
    o->currentMessageId = o->messageIds[k];
    o->messageSide = (o->messageSide + 1) & 1;
    o->messageTime = 90;
    o->messageCount--;
    return 1;
}
}
