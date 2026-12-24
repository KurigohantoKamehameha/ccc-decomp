#include "game/funcs.h"
#include "game/glyph_map.h"

extern "C" void GlyphMap_Unload(GlyphMap *glyphMap)
{
    if (glyphMap->cellHeight) {
        File_Free((int)(glyphMap->cellHeight));
        glyphMap->cellHeight = 0;
    }
}
