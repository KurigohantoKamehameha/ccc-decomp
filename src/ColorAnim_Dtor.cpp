#include "game/color_anim.h"
#include "game/color_anim_funcs.h"
#include "game/heap_funcs.h"

void ColorAnim_Dtor(ColorAnim *colorAnim, int flag)
{
    if (colorAnim) {
        ColorAnim_Unload(colorAnim);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), colorAnim);
    }
}
