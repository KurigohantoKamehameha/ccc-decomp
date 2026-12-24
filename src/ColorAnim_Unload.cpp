#include "game/funcs.h"
#include "game/color_anim.h"

extern "C" void ColorAnim_Unload(ColorAnim *r)
{
    if (r->data) {
        File_Free((int)(r->data));
        r->data = 0;
    }
}
