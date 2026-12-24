#include "game/palette_list.h"

extern "C" PaletteList *PaletteList_Ctor(PaletteList *f)
{
    f->entries = 0;
    f->count = 0;
    return f;
}
