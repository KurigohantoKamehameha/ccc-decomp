#include "game/vec.h"
#include "game/layout.h"
#include "game/save_menu.h"
extern char s_shar_32x32_00_5[1];
extern void Layout_SetPartOffsetNamed(Layout *, char *, Vec4 *);
void SaveMenu_MoveCursorPart(SaveMenu *o)
{
    Vec4 v;
    int *n = &o->params.cursor;
    float y = *n * 21.0f;
    v.x = 0.0f;
    v.y = y;
    Layout_SetPartOffsetNamed(&o->layout, s_shar_32x32_00_5, &v);
}
