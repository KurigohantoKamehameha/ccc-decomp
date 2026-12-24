#include "game/color_anim.h"
#include "game/color_anim_funcs.h"
#include "game/file_funcs.h"

void ColorAnim_LoadMode4(ColorAnim *colorAnim, char *src)
{
    colorAnim->data = File_Load(src, 4, 0, -1, 0, 0);
    ColorAnim_Relocate(colorAnim);
}
