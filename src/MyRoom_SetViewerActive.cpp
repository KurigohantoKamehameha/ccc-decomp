#include "game/save.h"
#include "game/my_room.h"
#include "game/actor_funcs.h"
#include "game/chara_viewer_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/my_room_funcs.h"
#include "game/screen_filter_funcs.h"

extern "C" {
void MyRoom_SetViewerActive(MyRoom *myRoom, unsigned char on)
{
    unsigned char prev = myRoom->viewerActive;
    Actor *a;
    if (on == 1) {
        ScreenFilter_SetEnabled(0);
        a = Actor_FindById(g_Save.playerId);
        if (a != 0)
            a->stateFlags &= ~0x54000;
        a = Actor_FindById(g_Save.servantId);
        if (a != 0)
            a->stateFlags |= 0x54000;
        myRoom->viewerActive = 1;
        if (prev != myRoom->viewerActive)
            FieldObj_PushDrawFlags(1);
    } else {
        ScreenFilter_SetEnabled(1);
        a = Actor_FindById(g_Save.playerId);
        if (a != 0)
            a->stateFlags |= 0x54000;
        a = Actor_FindById(g_Save.servantId);
        if (a != 0)
            a->stateFlags &= ~0x54000;
        myRoom->viewerActive = 0;
        if (prev != myRoom->viewerActive)
            FieldObj_PopDrawFlags();
    }
    if (myRoom->view != 0)
        CharaViewer_SetActive((CharaViewer *)myRoom->view, myRoom->viewerActive);
}
}
