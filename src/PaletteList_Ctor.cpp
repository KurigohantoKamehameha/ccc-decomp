#include "game/palette_list.h"

extern "C" PaletteList *PaletteList_Ctor(PaletteList *paletteList)
{
    paletteList->entries = 0;
    paletteList->count = 0;
    return paletteList;
}
