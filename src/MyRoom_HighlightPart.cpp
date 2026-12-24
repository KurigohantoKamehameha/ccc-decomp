#include "game/mob.h"
#include "game/layout.h"
#include "game/my_room.h"

extern "C" {
extern char D_089BD0B0[1];
extern LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
extern void Layout_SetPartColorNamed(Layout *, const char *, LayoutColor);

void MyRoom_HighlightPart(MyRoom *myRoom, const char *name, unsigned char both)
{
    Layout *l = &myRoom->background;
    LayoutColor c = Layout_GetPartColorNamed(l, name);
    c.rgba[0] = 0xD;
    c.rgba[1] = 0x30;
    c.rgba[2] = 0x48;
    Layout_SetPartColorNamed(l, name, c);
    if (both) {
        LayoutColor d = Layout_GetPartColorNamed(l, D_089BD0B0);
        d.rgba[0] = 0xD;
        d.rgba[1] = 0x30;
        d.rgba[2] = 0x48;
        Layout_SetPartColorNamed(l, D_089BD0B0, d);
    }
}
}
