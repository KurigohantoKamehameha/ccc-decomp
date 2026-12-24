#include "game/funcs.h"
#include "game/glyph_map.h"

extern "C" void GlyphMap_Unload(GlyphMap *h)
{
    if (h->cellHeight) {
        File_Free((int)(h->cellHeight));
        h->cellHeight = 0;
    }
}
