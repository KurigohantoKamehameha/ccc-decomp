#include "game/glyph_map.h"
#include "game/file_funcs.h"
#include "game/glyph_map_funcs.h"

void GlyphMap_Unload(GlyphMap *glyphMap)
{
    if (glyphMap->cellHeight) {
        File_Free((void *)glyphMap->cellHeight);
        glyphMap->cellHeight = 0;
    }
}
