#include "game/fade_rect.h"

extern "C" void FadeRect_FadeOut(FadeRect *rect)
{
    rect->flags = 2;
}
