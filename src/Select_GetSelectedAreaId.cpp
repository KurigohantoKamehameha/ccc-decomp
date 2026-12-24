#include "game/select.h"
#include "game/select_funcs.h"

int Select_GetSelectedAreaId(Select *p0)
{
    int r0 = Select_GetAreaId(p0, p0->row);
    return r0;
}
