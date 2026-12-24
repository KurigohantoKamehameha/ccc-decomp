#include "game/logo.h"
#include "game/logo_funcs.h"

extern "C" Logo *g_Logo;

int Logo_IsDone(void)
{
    if (g_Logo == 0) {
        return 0;
    }
    return (g_Logo->flags & 1);
}
