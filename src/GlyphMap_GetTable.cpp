#include "game/glyph_map.h"

extern "C" void *GlyphMap_GetTable(GlyphMap *glyphMap)
{
    return ((void *)glyphMap->cellHeight);
}
