#include "game/funcs.h"
#include "game/palette_anim.h"
struct Y { int a, b, c; Y* link; };

extern "C" void PaletteAnim_Dtor(PaletteAnim* o, int flag){ if (o) { o->texture = 0; if (flag & 1) Mem_Free(o); } }
