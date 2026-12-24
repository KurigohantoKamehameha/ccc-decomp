#include "game/progress_funcs.h"

extern "C" int g_Progress;

int Progress_IsDone(void)
{
    if (g_Progress != 0) {
        return 0;
    }
    return 1;
}
