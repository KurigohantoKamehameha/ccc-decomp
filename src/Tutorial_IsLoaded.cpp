#include "game/tutorial_funcs.h"
#include "game/tutorial_globals.h"

int Tutorial_IsLoaded(void)
{
    if (g_Tutorial != 0) {
        int result = Tutorial_IsReady((Tutorial *)g_Tutorial);
        return (result & 0xFF);
    }
    return 1;
}
