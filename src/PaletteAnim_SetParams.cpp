#include "game/palette_anim.h"
#include "game/palette_anim_funcs.h"

void PaletteAnim_SetParams(PaletteAnim *paletteAnim, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float x)
{
    paletteAnim->row = r;
    paletteAnim->start = g;
    paletteAnim->backwards = b;
    paletteAnim->count = a;
    paletteAnim->speed = x;
}
