#include "game/layout.h"
#include "game/my_room.h"
#include "game/layout_funcs.h"
#include "game/my_room_funcs.h"
#include "game/se_funcs.h"

extern "C" {
extern unsigned int g_LayoutHidden;

void MyRoom_PlayMotion(MyRoom *myRoom, int id, unsigned char rev, unsigned char loop)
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
        Layout_ClearFlags(&myRoom->main, g_LayoutHidden);
        if (rev)
            Layout_TryPlayMotion(&myRoom->main, id, 1, loop);
        else
            Layout_PlayMotion(&myRoom->main, id, 1, loop);
        Layout_Update(&myRoom->main);
    } else {
        Layout_SetFlags(&myRoom->main, g_LayoutHidden);
        if (rev)
            Layout_TryPlayMotion(&myRoom->background, id, 1, loop);
        else
            Layout_PlayMotion(&myRoom->background, id, 1, loop);
    }
}
}
