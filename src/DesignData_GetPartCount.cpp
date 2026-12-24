#include "game/design_data.h"
#include "game/design_data_funcs.h"

int DesignData_GetPartCount(DesignData *designData)
{
    if (designData)
        return designData->partCount;
    return 0;
}
