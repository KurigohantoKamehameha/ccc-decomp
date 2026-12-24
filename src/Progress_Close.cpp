#include "game/progress.h"

extern "C" Progress *g_Progress;

extern "C" void Progress_Close(void)
{
    if (g_Progress) {
        g_Progress->done = 1;
        g_Progress = 0;
    }
}
