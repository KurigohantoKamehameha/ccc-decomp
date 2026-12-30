#ifndef GAME_LAYOUT_PART_POS_H
#define GAME_LAYOUT_PART_POS_H

#include "game/layout_funcs.h"

// The callers have position types of their own, which all start with x and y.
template <class Pos> inline void Layout_ReadPartPos(Layout *layout, const char *const &part, Pos &pos)
{
    Layout_GetPartPos(layout, Layout_FindPart(layout, part), (Vec2 *)&pos);
}

#endif
