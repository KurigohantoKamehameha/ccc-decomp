#include "game/area_shape_funcs.h"
#include "game/d_list_funcs.h"
#include "game/area_shape_globals.h"

void AreaShape_InitList(void)
{
    DList_Init((DListNode *)((char *)&g_AreaShapeList));
}
