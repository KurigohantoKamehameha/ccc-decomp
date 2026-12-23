#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef struct O { char p0[0x50]; Layout a; char b[1]; } O;
extern unsigned int g_LayoutHidden;
void Layout_TryPlayMotion(Layout *, int, unsigned char, unsigned char);
void Layout_Update(Layout *);
void MyRoom_PlayMotion(O *o, int id, unsigned char rev, unsigned char loop)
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
        Layout_ClearFlags(o->b, g_LayoutHidden);
        if (rev) Layout_TryPlayMotion(o->b, id, 1, loop);
        else Layout_PlayMotion(o->b, id, 1, loop);
        Layout_Update(o->b);
    } else {
        Layout_SetFlags(o->b, g_LayoutHidden);
        if (rev) Layout_TryPlayMotion(&o->a, id, 1, loop);
        else Layout_PlayMotion(&o->a, id, 1, loop);
    }
}
