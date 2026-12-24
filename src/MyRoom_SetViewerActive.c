#include "game/save.h"
#include "game/my_room.h"
typedef struct Actor { char pad0[0x40]; unsigned int flags; } Actor;

void ScreenFilter_SetEnabled(int a);
Actor *Actor_FindById(int id);
void FieldObj_PushDrawFlags(int a);
void FieldObj_PopDrawFlags(void);
void CharaViewer_SetActive(void *view, unsigned char on);
void MyRoom_SetViewerActive(MyRoom *p, unsigned char on)
{
    unsigned char prev = p->viewerActive;
    Actor *a;
    if (on == 1) {
        ScreenFilter_SetEnabled(0);
        a = Actor_FindById(g_Save.playerId);
        if (a != 0)
            a->flags &= ~0x54000;
        a = Actor_FindById(g_Save.servantId);
        if (a != 0)
            a->flags |= 0x54000;
        p->viewerActive = 1;
        if (prev != p->viewerActive)
            FieldObj_PushDrawFlags(1);
    } else {
        ScreenFilter_SetEnabled(1);
        a = Actor_FindById(g_Save.playerId);
        if (a != 0)
            a->flags |= 0x54000;
        a = Actor_FindById(g_Save.servantId);
        if (a != 0)
            a->flags &= ~0x54000;
        p->viewerActive = 0;
        if (prev != p->viewerActive)
            FieldObj_PopDrawFlags();
    }
    if (p->view != 0)
        CharaViewer_SetActive(p->view, p->viewerActive);
}
