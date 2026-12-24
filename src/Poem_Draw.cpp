#include "game/poem_funcs.h"
#include "game/fade_rect_funcs.h"

extern "C" int Layout_Draw(int);

void Poem_Draw(int p0)
{
    FadeRect_Draw((FadeRect *)(p0 + 272));
    Layout_Draw((p0 + 80));
    Layout_Draw((p0 + 176));
}
