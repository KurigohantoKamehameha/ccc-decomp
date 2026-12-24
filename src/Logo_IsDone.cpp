#include "game/logo.h"
#include "game/logo_funcs.h"
#include "game/logo_globals.h"

int Logo_IsDone(void)
{
    if (g_Logo == 0) {
        return 0;
    }
    return (g_Logo->flags & 1);
}
