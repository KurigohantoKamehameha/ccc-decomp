#include "game/glyph_map.h"

extern "C" void *GlyphMap_GetTable(GlyphMap *h)
{
    return ((void *)h->cellHeight);
}
