#include "game/fade_rect.h"

extern "C" void FadeRect_SetDuration(FadeRect *rect, int layer)
{
    rect->layer = layer;
}
