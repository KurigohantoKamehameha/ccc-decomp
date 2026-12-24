#include "game/save.h"
#include "game/my_room.h"
#include "game/actor_funcs.h"

extern "C" {
void ScreenFilter_SetEnabled(int a);
void FieldObj_PushDrawFlags(int a);
void FieldObj_PopDrawFlags(void);
void CharaViewer_SetActive(void *view, unsigned char on);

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
        CharaViewer_SetActive(myRoom->view, myRoom->viewerActive);
}
}
