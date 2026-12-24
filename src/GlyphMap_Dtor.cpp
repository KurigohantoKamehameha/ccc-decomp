#include "game/glyph_map.h"

extern "C" void GlyphMap_Unload(GlyphMap *);
extern "C" void Mem_Free(void *);

extern "C" void GlyphMap_Dtor(GlyphMap *h, int flag)
{
    if (h) {
        GlyphMap_Unload(h);
        if (flag & 1)
            Mem_Free(h);
    }
}
