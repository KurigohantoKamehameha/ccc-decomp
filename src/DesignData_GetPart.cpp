#include "game/design_parts.h"
#include "game/design_data.h"
#include "game/design_data_funcs.h"

DesignPart *DesignData_GetPart(DesignData *designData, int i)
{
    if (i < designData->partCount)
        return &designData->parts[i];
    return 0;
}
