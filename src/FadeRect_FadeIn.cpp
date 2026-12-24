#include "game/fade_rect.h"

extern "C" void FadeRect_FadeIn(FadeRect *rect)
{
    rect->frame = 0;
    rect->flags = 1;
}
