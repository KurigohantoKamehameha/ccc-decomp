#ifndef GAME_LAYOUT_PARTS_H
#define GAME_LAYOUT_PARTS_H

#include "game/layout.h"
#include "game/layout_funcs.h"

#ifdef __cplusplus
inline void SetAllPartAlpha(Layout *layout, LayoutColor color)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_SetPartAlpha(layout, i, color);
}

inline void SetAllPartColor(Layout *layout, LayoutColor color)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_SetPartColor(layout, i, color);
}

inline void OverrideAllPartColors(Layout *layout, LayoutColor color)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_OverridePartColor(layout, i, color);
}
#endif

#endif
