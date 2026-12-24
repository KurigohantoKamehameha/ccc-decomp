#include "game/design_parts.h"
#include "game/design_data.h"

extern "C" DesignPart *DesignData_GetPart(DesignData *designData, int i)
{
    if (i < designData->partCount)
        return &designData->parts[i];
    return 0;
}
