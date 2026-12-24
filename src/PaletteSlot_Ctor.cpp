#include "game/palette_list.h"

extern "C" PaletteListEntry *PaletteSlot_Ctor(PaletteListEntry *f)
{
    f->palette = 0;
    f->kind = -1;
    return f;
}
