#include "game/glyph_map.h"
#include "game/font_funcs.h"
#include "game/glyph_map_funcs.h"

struct T {
    int w[3];
};

extern "C" GlyphMap g_GlyphMap0, g_GlyphMap1, g_GlyphMap2;
extern "C" T D_08A297E0, D_08A297EC, D_08A297F8;
extern "C" void __record_needed_destruction(T *);

void Font_InitStatic(void)
{
    GlyphMap_Ctor(&g_GlyphMap0);
    __record_needed_destruction(&D_08A297E0);
    GlyphMap_Ctor(&g_GlyphMap1);
    __record_needed_destruction(&D_08A297EC);
    GlyphMap_Ctor(&g_GlyphMap2);
    __record_needed_destruction(&D_08A297F8);
}
