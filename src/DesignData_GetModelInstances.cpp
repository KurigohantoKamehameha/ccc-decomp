#include "game/design_parts.h"
#include "game/design_data.h"

extern "C" int DesignData_GetModelInstances(DesignData *m, int i)
{
    if (i < m->modelCount)
        return m->models[i].instances;
    return 0;
}
