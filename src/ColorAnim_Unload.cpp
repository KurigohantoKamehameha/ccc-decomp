#include "game/color_anim.h"
#include "game/color_anim_funcs.h"
#include "game/file_funcs.h"

void ColorAnim_Unload(ColorAnim *colorAnim)
{
    if (colorAnim->data) {
        File_Free(colorAnim->data);
        colorAnim->data = 0;
    }
}
