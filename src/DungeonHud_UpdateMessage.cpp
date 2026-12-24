#include "game/dungeon_hud.h"

extern "C" {
int DungeonHud_PopMessage(struct DungeonHud *);
void PopupDialog_SetText(void *, void *, int);
void PopupDialog_SetState(void *, int);
int PopupDialog_IsOpen(void *);
void PopupDialog_Update(void *);

void DungeonHud_UpdateMessage(DungeonHud *dungeonHud)
{
    int t;
    switch (dungeonHud->state) {
    case 0:
        if (!DungeonHud_PopMessage(dungeonHud))
            break;
        PopupDialog_SetText(dungeonHud->messagePopup, dungeonHud->currentMessage, 0);
        dungeonHud->shownMessageId = dungeonHud->currentMessageId;
        dungeonHud->state++;
        dungeonHud->messageTimer = 0;
    case 1:
        t = dungeonHud->messageTimer;
        if ((t >= 0x1F && dungeonHud->messageCount) || dungeonHud->messageTime < t) {
            PopupDialog_SetState(dungeonHud->messagePopup, 3);
            dungeonHud->state++;
        } else {
            dungeonHud->messageTimer = t + 1;
            break;
        }
    case 2:
        if (!PopupDialog_IsOpen(dungeonHud->messagePopup)) {
            dungeonHud->state = 0;
            dungeonHud->messageSide = 0;
        }
        break;
    }
    if (dungeonHud->state)
        PopupDialog_Update(dungeonHud->messagePopup);
}
}
