#include "game/glyph_map.h"

extern "C" GlyphMap *GlyphMap_Ctor(GlyphMap *h)
{
    h->cellHeight = 0;
    return h;
}
