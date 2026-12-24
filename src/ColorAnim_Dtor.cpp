#include "game/funcs.h"
#include "game/color_anim.h"
extern "C" void ColorAnim_Unload(ColorAnim *);

extern "C" void ColorAnim_Dtor(ColorAnim *r, int flag)
{
    if (r) {
        ColorAnim_Unload(r);
        if (flag & 1)
            Heap_FreeOrFail(Heap_Get(3), r);
    }
}
