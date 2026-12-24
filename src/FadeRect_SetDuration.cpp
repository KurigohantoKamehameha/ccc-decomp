#include "game/fade_rect.h"

extern "C" void FadeRect_SetDuration(FadeRect *rect, int x)
{
    rect->layer = x;
}
