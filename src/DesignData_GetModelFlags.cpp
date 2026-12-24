#include "game/design_parts.h"
#include "game/design_data.h"

extern "C" int DesignData_GetModelFlags(DesignData *m, int i)
{
    if (i < m->modelCount)
        return m->models[i].flags;
    return 0;
}
