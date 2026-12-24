#include "game/vec.h"
#include "game/layout.h"
#include "game/save_menu.h"
#include "game/layout_funcs.h"
#include "game/save_menu_funcs.h"

extern "C" {
extern char s_shar_32x32_00_5[1];

void SaveMenu_MoveCursorPart(SaveMenu *menu)
{
    Vec4 v;
    int *n = &menu->params.cursor;
    float y = *n * 21.0f;
    v.x = 0.0f;
    v.y = y;
    Layout_SetPartOffsetNamed(&menu->layout, s_shar_32x32_00_5, (const Vec2 *)&v);
}
}
