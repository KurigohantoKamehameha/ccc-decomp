#include "game/palette_anim.h"
#include "game/mem_funcs.h"
#include "game/palette_anim_funcs.h"

void PaletteAnim_Dtor(PaletteAnim *paletteAnim, int flag)
{
    if (paletteAnim) {
        paletteAnim->texture = 0;
        if (flag & 1)
            Mem_Free(paletteAnim);
    }
}
