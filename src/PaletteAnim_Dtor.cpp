#include "game/funcs.h"
#include "game/palette_anim.h"

extern "C" void PaletteAnim_Dtor(PaletteAnim *paletteAnim, int flag)
{
    if (paletteAnim) {
        paletteAnim->texture = 0;
        if (flag & 1)
            Mem_Free(paletteAnim);
    }
}
