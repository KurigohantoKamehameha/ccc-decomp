#include "game/dungeon_next.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"

void DungeonNext_Show(DungeonNext *next)
{
    Layout *layout = &next->layout;
    Layout_ClearFlags(layout, g_LayoutHidden);
    Layout_PlayMotion(layout, 0x12, 1, 0);
    next->visible = 1;
}
