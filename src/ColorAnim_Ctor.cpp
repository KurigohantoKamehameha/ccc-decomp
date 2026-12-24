#include "game/color_anim.h"

extern "C" ColorAnim *ColorAnim_Ctor(ColorAnim *colorAnim)
{
    colorAnim->data = 0;
    return colorAnim;
}
