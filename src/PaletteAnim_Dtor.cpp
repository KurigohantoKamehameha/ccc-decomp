#include "game/funcs.h"
#include "game/palette_anim.h"

extern "C" void PaletteAnim_Dtor(PaletteAnim *o, int flag)
{
    if (o) {
        o->texture = 0;
        if (flag & 1)
            Mem_Free(o);
    }
}
