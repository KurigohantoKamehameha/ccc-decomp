#include "game/funcs.h"
#include "game/color_anim.h"

extern "C" void ColorAnim_Unload(ColorAnim *colorAnim)
{
    if (colorAnim->data) {
        File_Free((int)(colorAnim->data));
        colorAnim->data = 0;
    }
}
