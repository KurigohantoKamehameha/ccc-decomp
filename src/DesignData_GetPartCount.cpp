#include "game/design_data.h"

extern "C" int DesignData_GetPartCount(DesignData *designData)
{
    if (designData)
        return designData->partCount;
    return 0;
}
