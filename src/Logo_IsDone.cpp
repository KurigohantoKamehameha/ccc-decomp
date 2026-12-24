#include "game/logo.h"

extern "C" Logo *g_Logo;

extern "C" int Logo_IsDone(void)
{
    if (g_Logo == 0) {
        return 0;
    }
    return (g_Logo->flags & 1);
}
