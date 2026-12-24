#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/my_room.h"
extern unsigned int g_LayoutHidden;
void Layout_TryPlayMotion(Layout *, int, unsigned char, unsigned char);
void Layout_Update(Layout *);

void MyRoom_PlayMotion(MyRoom *o, int id, unsigned char rev, unsigned char loop)
{
    int on = 0;
    switch (id) {
    case 7:
    case 9:
        Se_Play(0x21A);
    case 8:
        on = 1;
        break;
    }
    if (on) {
        Layout_ClearFlags(((char *)&o->main), g_LayoutHidden);
        if (rev)
            Layout_TryPlayMotion(((char *)&o->main), id, 1, loop);
        else
            Layout_PlayMotion(((char *)&o->main), id, 1, loop);
        Layout_Update(((char *)&o->main));
    } else {
        Layout_SetFlags(((char *)&o->main), g_LayoutHidden);
        if (rev)
            Layout_TryPlayMotion(&o->background, id, 1, loop);
        else
            Layout_PlayMotion(&o->background, id, 1, loop);
    }
}
