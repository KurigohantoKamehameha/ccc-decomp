#include "game/design_parts.h"
#include "game/design_data.h"

extern "C" DesignPart *DesignData_GetPart(DesignData *m, int i)
{
    if (i < m->partCount)
        return &m->parts[i];
    return 0;
}
