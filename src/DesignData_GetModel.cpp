#include "game/design_parts.h"
#include "game/design_data.h"

extern "C" DesignModel *DesignData_GetModel(DesignData *m, int i)
{
    if (i < m->modelCount)
        return &m->models[i];
    return 0;
}
