#include "game/design_data.h"

extern "C" int DesignData_GetModelCount(DesignData *m)
{
    if (m)
        return m->modelCount;
    return 0;
}
