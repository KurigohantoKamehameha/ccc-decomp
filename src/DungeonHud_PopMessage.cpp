#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
int DungeonHud_PopMessage(DungeonHud *dungeonHud)
{
    int k;
    if (dungeonHud->messageCount == 0)
        return 0;
    k = (dungeonHud->messageWrite - dungeonHud->messageCount) & 0x1F;
    strcpy(dungeonHud->currentMessage, dungeonHud->message[k]);
    dungeonHud->currentMessageId = dungeonHud->messageIds[k];
    dungeonHud->messageSide = (dungeonHud->messageSide + 1) & 1;
    dungeonHud->messageTime = 90;
    dungeonHud->messageCount--;
    return 1;
}
}
