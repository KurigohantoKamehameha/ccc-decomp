#include "game/fade_rect.h"
#include "game/fade_rect_funcs.h"

void FadeRect_SetDuration(FadeRect *rect, int layer)
{
    rect->layer = layer;
}
