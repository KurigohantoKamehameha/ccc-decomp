#include "game/design_data.h"

extern "C" int DesignData_GetPartCount(DesignData *m)
{
    if (m)
        return m->partCount;
    return 0;
}
