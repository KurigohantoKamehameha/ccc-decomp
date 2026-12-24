#include "game/glyph_map.h"
#include "game/glyph_map_funcs.h"
#include "game/mem_funcs.h"

void GlyphMap_Dtor(GlyphMap *glyphMap, int flag)
{
    if (glyphMap) {
        GlyphMap_Unload(glyphMap);
        if (flag & 1)
            Mem_Free(glyphMap);
    }
}
