#include "game/area_shape_funcs.h"
#include "game/d_list_funcs.h"

extern "C" char g_AreaShapeList[];

void AreaShape_InitList(void)
{
    DList_Init((DListNode *)g_AreaShapeList);
}
