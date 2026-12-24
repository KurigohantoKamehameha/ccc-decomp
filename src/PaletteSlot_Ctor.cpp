#include "game/palette_list.h"
#include "game/palette_slot_funcs.h"

PaletteListEntry *PaletteSlot_Ctor(PaletteListEntry *paletteListEntry)
{
    paletteListEntry->palette = 0;
    paletteListEntry->kind = -1;
    return paletteListEntry;
}
