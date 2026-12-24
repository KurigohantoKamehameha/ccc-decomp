#include "game/select.h"

extern "C" int Select_GetAreaId(Select *, int);

extern "C" int Select_GetSelectedAreaId(Select *p0)
{
    int r0 = Select_GetAreaId(p0, p0->row);
    return r0;
}
