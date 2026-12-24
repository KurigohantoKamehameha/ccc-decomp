#include "game/glyph_map.h"

extern "C" void GlyphMap_Unload(GlyphMap *);
extern "C" void Mem_Free(void *);

extern "C" void GlyphMap_Dtor(GlyphMap *glyphMap, int flag)
{
    if (glyphMap) {
        GlyphMap_Unload(glyphMap);
        if (flag & 1)
            Mem_Free(glyphMap);
    }
}
