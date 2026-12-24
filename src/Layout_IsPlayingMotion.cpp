#include "game/layout_funcs.h"

extern "C" int Layout_IsPlayingMotion(Layout *layout, int motion)
{
    if (motion == layout->motion)
        return Layout_IsPlaying(layout);
    return 0;
}
