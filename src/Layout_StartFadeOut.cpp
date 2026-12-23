extern "C" {

#include "game/layout_funcs.h"

extern unsigned int g_LayoutFadeActive;
extern unsigned int g_LayoutFadingOut;

static inline float Clamp(const float &value, const float &minimum, const float &maximum)
{
    float result = minimum;
    if (minimum <= value) {
        result = maximum < value ? maximum : value;
    }
    return result;
}

void Layout_StartFadeOut(Layout *layout, float x, float y)
{
    float minimum = 0.0f;
    float maximum = 1.0f;
    float clampedX = Clamp(x, minimum, maximum);
    layout->fade = clampedX;
    float clampedY = Clamp(y, minimum, maximum);
    layout->fadeStep = clampedY;
    Layout_SetFlags(layout, g_LayoutFadeActive);
    Layout_SetFlags(layout, g_LayoutFadingOut);
}

}
