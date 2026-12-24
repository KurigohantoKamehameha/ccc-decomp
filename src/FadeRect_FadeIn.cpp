#include "game/fade_rect.h"
#include "game/fade_rect_funcs.h"

void FadeRect_FadeIn(FadeRect *rect)
{
    rect->frame = 0;
    rect->flags = 1;
}
