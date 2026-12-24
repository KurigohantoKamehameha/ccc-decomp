#include "game/vec.h"
#include "game/layout.h"

typedef struct { char pad[0x50]; Layout layout; char padB0[0xB0]; int count; } Obj;
extern char s_shar_32x32_00_5[1];
extern void Layout_SetPartOffsetNamed(Layout *, char *, Vec4 *);
void SaveMenu_MoveCursorPart(Obj *o)
{
    Vec4 v;
    int *n = &o->count;
    float y = *n * 21.0f;
    v.x = 0.0f;
    v.y = y;
    Layout_SetPartOffsetNamed(&o->layout, s_shar_32x32_00_5, &v);
}
