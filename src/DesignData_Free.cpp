#include "game/design_data_funcs.h"
#include "game/file_funcs.h"

void DesignData_Free(void *h)
{
    if (h)
        File_Free(h);
}
