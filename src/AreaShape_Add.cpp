#include "game/area_shape_funcs.h"
#include "game/d_list_funcs.h"

extern "C" char g_AreaShapeList[];

void AreaShape_Add(DesignMarker *designMarker)
{
    int r0 = (int)AreaShape_New(designMarker);
    DList_InsertBefore((DListNode *)(&g_AreaShapeList), (DListNode *)(r0 + 16));
}
