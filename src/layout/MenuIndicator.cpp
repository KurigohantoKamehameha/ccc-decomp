#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/vec.h"

void MenuIndicator_Init(Layout *indicator)
{
    Layout_Setup(indicator, 0x40A, 0x40A, 0x134, 0, 0);
    Layout_SetPart(indicator, 0, 0x134000F);
    Layout_TryPlayMotion(indicator, 0, 1, 0);
    Layout_SetLayer(indicator, 0);
    Layout_SetPriority(indicator, 0xE);
}

void MenuIndicator_Release(Layout *layout)
{
    struct Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    Layout_SetAllPartOffsets(layout, (const Vec2 *)&v);
    Layout_Release(layout);
}

void MenuIndicator_Update(Layout *layout)
{
    Layout_Update(layout);
}

void MenuIndicator_Draw(Layout *layout)
{
    Layout_Draw(layout);
}
