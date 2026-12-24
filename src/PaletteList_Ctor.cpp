#include "game/palette_list.h"
#include "game/palette_list_funcs.h"

PaletteList *PaletteList_Ctor(PaletteList *paletteList)
{
    paletteList->entries = 0;
    paletteList->count = 0;
    return paletteList;
}
