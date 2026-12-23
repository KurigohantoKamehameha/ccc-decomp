#include "game/layout_funcs.h"

extern "C" int Layout_IsPlayingMotion(Layout *l, int motion)
{
    if (motion == l->motion)
        return Layout_IsPlaying(l);
    return 0;
}
