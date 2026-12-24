#include "game/vec.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"

void MenuIndicator_Release(Layout *layout)
{
    struct Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    Layout_SetAllPartOffsets(layout, (const Vec2 *)&v);
    Layout_Release(layout);
}
