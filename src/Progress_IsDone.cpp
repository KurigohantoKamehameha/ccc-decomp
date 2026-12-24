#include "game/progress_funcs.h"
#include "game/progress_globals.h"

int Progress_IsDone(void)
{
    if (g_Progress != 0) {
        return 0;
    }
    return 1;
}
