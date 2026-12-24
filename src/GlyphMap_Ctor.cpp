#include "game/glyph_map.h"

extern "C" GlyphMap *GlyphMap_Ctor(GlyphMap *glyphMap)
{
    glyphMap->cellHeight = 0;
    return glyphMap;
}
