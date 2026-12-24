#include "game/fade_rect.h"
#include "game/fade_rect_funcs.h"

void FadeRect_FadeOut(FadeRect *rect)
{
    rect->flags = 2;
}
