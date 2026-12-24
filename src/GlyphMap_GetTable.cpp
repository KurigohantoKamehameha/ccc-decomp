#include "game/glyph_map.h"
#include "game/glyph_map_funcs.h"

void *GlyphMap_GetTable(GlyphMap *glyphMap)
{
    return ((void *)glyphMap->cellHeight);
}
