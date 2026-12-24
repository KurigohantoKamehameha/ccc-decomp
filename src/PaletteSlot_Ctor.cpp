#include "game/palette_list.h"

extern "C" PaletteListEntry *PaletteSlot_Ctor(PaletteListEntry *paletteListEntry)
{
    paletteListEntry->palette = 0;
    paletteListEntry->kind = -1;
    return paletteListEntry;
}
