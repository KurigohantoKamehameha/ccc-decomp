#include "game/color_anim.h"

extern "C" ColorAnim *ColorAnim_Ctor(ColorAnim *r)
{
    r->data = 0;
    return r;
}
