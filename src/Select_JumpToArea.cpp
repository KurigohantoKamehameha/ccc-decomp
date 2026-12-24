#include "game/field_funcs.h"
#include "game/select_funcs.h"

void Select_JumpToArea(Select *select)
{
    int r0 = Select_GetSelectedAreaId(select);
    int r1 = Select_GetEntryPoint(select);
    Field_RequestArea(r0, r1);
}
