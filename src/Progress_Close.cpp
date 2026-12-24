#include "game/progress.h"
#include "game/progress_funcs.h"

extern "C" Progress *g_Progress;

void Progress_Close(void)
{
    if (g_Progress) {
        g_Progress->done = 1;
        g_Progress = 0;
    }
}
