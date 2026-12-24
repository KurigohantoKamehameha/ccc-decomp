#include "game/glyph_map.h"
#include "game/glyph_map_funcs.h"

GlyphMap *GlyphMap_Ctor(GlyphMap *glyphMap)
{
    glyphMap->cellHeight = 0;
    return glyphMap;
}
