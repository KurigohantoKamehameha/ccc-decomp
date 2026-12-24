#include "game/progress.h"
#include "game/progress_funcs.h"
#include "game/progress_globals.h"

void Progress_Close(void)
{
    if (g_Progress) {
        g_Progress->done = 1;
        g_Progress = 0;
    }
}
