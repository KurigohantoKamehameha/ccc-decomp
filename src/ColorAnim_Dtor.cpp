#include "game/funcs.h"
#include "game/color_anim.h"
extern "C" void ColorAnim_Unload(ColorAnim *);

extern "C" void ColorAnim_Dtor(ColorAnim *colorAnim, int flag)
{
    if (colorAnim) {
        ColorAnim_Unload(colorAnim);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), colorAnim);
    }
}
