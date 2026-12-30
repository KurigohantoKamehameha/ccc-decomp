#include "missing.h"

#include "../platform/platform.h"

int Psp_Missing(const char *name, int *seen)
{
    if (!*seen) {
        *seen = 1;
        Platform_Log(name);
    }
    return 0;
}
