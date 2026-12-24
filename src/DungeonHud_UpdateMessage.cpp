#include "game/dungeon_hud.h"

extern "C" {
int DungeonHud_PopMessage(struct DungeonHud *);
void PopupDialog_SetText(void *, void *, int);
void PopupDialog_SetState(void *, int);
int PopupDialog_IsOpen(void *);
void PopupDialog_Update(void *);

void DungeonHud_UpdateMessage(struct DungeonHud *o)
{
    int t;
    switch (o->state) {
    case 0:
        if (!DungeonHud_PopMessage(o))
            break;
        PopupDialog_SetText(o->messagePopup, o->currentMessage, 0);
        o->shownMessageId = o->currentMessageId;
        o->state++;
        o->messageTimer = 0;
    case 1:
        t = o->messageTimer;
        if ((t >= 0x1F && o->messageCount) || o->messageTime < t) {
            PopupDialog_SetState(o->messagePopup, 3);
            o->state++;
        } else {
            o->messageTimer = t + 1;
            break;
        }
    case 2:
        if (!PopupDialog_IsOpen(o->messagePopup)) {
            o->state = 0;
            o->messageSide = 0;
        }
        break;
    }
    if (o->state)
        PopupDialog_Update(o->messagePopup);
}
}
