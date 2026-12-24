#include "game/d_list_funcs.h"
#include "game/area_shape_funcs.h"

extern "C" int Mem_Free(int);

void AreaShape_Delete(AreaShape *areaShape)
{
    int p0 = (int)areaShape;
    DList_Remove((DListNode *)(p0 + 16));
    Mem_Free(p0);
}
