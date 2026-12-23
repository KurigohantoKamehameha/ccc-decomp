#include "game/palette_anim.h"

struct Y { int a, b, c; Y* link; };

extern "C" void PaletteAnim_Clear(PaletteAnim* o){ o->savedClut = 0; o->f408 = 0; o->texture = 0; o->time = 0.0f; }
