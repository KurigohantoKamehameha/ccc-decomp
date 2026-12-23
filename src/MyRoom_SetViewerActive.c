#include "game/save.h"
typedef struct Actor { char pad0[0x40]; unsigned int flags; } Actor;
typedef struct Panel { char pad0[0x1AC]; void *view; char pad1B0[0x5E7 - 0x1B0]; unsigned char on; } Panel;
void ScreenFilter_SetEnabled(int a);
Actor *Actor_FindById(int id);
void FieldObj_PushDrawFlags(int a);
void FieldObj_PopDrawFlags(void);
void CharaViewer_SetActive(void *view, unsigned char on);
void MyRoom_SetViewerActive(Panel *p, unsigned char on)
{
    unsigned char prev = p->on;
    Actor *a;
    if (on == 1) {
        ScreenFilter_SetEnabled(0);
        a = Actor_FindById(g_Save.f8);
        if (a != 0)
            a->flags &= ~0x54000;
        a = Actor_FindById(g_Save.f24);
        if (a != 0)
            a->flags |= 0x54000;
        p->on = 1;
        if (prev != p->on)
            FieldObj_PushDrawFlags(1);
    } else {
        ScreenFilter_SetEnabled(1);
        a = Actor_FindById(g_Save.f8);
        if (a != 0)
            a->flags |= 0x54000;
        a = Actor_FindById(g_Save.f24);
        if (a != 0)
            a->flags &= ~0x54000;
        p->on = 0;
        if (prev != p->on)
            FieldObj_PopDrawFlags();
    }
    if (p->view != 0)
        CharaViewer_SetActive(p->view, p->on);
}
