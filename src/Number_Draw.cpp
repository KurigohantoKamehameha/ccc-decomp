#include "game/number_funcs.h"

extern "C" {
extern char g_NumberDigitImages[1];

void Number_Draw(void *pos, int value, int width, unsigned int align, int color, int layer, int prio)
{
    float local_20[4];

    local_20[0] = 12.0;
    local_20[1] = 20.0;
    Number_DrawEx((int *)g_NumberDigitImages, (Vec2A *)local_20, (Vec2A *)((float *)pos), value, width, align, color, layer, prio, 0, 0);
    return;
}
}
