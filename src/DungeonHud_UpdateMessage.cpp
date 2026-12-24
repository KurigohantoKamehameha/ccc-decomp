#include "game/dungeon_hud.h"
#include "game/dungeon_hud_funcs.h"
#include "game/popup_dialog_funcs.h"

extern "C" {
void DungeonHud_UpdateMessage(DungeonHud *dungeonHud)
{
    int t;
    switch (dungeonHud->state) {
    case 0:
        if (!DungeonHud_PopMessage(dungeonHud))
            break;
        PopupDialog_SetText((PopupDialog *)dungeonHud->messagePopup, dungeonHud->currentMessage, 0);
        dungeonHud->shownMessageId = dungeonHud->currentMessageId;
        dungeonHud->state++;
        dungeonHud->messageTimer = 0;
    case 1:
        t = dungeonHud->messageTimer;
        if ((t >= 0x1F && dungeonHud->messageCount) || dungeonHud->messageTime < t) {
            PopupDialog_SetState((PopupDialog *)dungeonHud->messagePopup, 3);
            dungeonHud->state++;
        } else {
            dungeonHud->messageTimer = t + 1;
            break;
        }
    case 2:
        if (!PopupDialog_IsOpen((PopupDialog *)dungeonHud->messagePopup)) {
            dungeonHud->state = 0;
            dungeonHud->messageSide = 0;
        }
        break;
    }
    if (dungeonHud->state)
        PopupDialog_Update((SvtSelect *)dungeonHud->messagePopup);
}
}
