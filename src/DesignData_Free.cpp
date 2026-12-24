#include "game/funcs.h"

extern "C" void DesignData_Free(void *h)
{
    if (h)
        File_Free((int)(h));
}
