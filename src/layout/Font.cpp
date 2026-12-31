#include "game/ref.h"
#include "game/by_language.h"
#include "game/file_funcs.h"
#include "game/font_funcs.h"
#include "game/font_globals.h"
#include "game/glyph_map.h"
#include "game/glyph_map_funcs.h"
#include "game/tex_bank_funcs.h"

struct H {
    int a, b;
    REF(void) h;
};

void Font_LoadGlyphMap(void *mapArg, const char *name)
{
    H *map = (H *)mapArg;
    map->h = File_Load(name, 0, 0, -1, 0, 0);
}

void Font_SetCellSize(int *size, int width, int height)
{
    size[0] = width;
    size[1] = height;
}

int Font_Init(void)
{
    TexBank_Load("font.txb", 0x20, 0);
    TexBank_Load((char *)BY_LANGUAGE("ruby.txb", English_HasSmallRuby() ? "ruby.txb" : "font.txb"), 0x21, 0);
    Font_LoadGlyphMap(&g_GlyphMap1, "kanzi.bin");
    Font_LoadGlyphMap(&g_GlyphMap0, "kanzi.bin");
    Font_LoadGlyphMap(&g_GlyphMap2, BY_LANGUAGE("ruby.bin", English_HasSmallRuby() ? "ruby.bin" : "kanzi.bin"));
    Font_SetCellSize((int *)&g_GlyphMap1, 0x10, 0x10);
    Font_SetCellSize((int *)&g_GlyphMap0, 0x10, 0x10);
    Font_SetCellSize((int *)&g_GlyphMap2, BY_LANGUAGE(0x9, English_HasSmallRuby() ? 0x9 : 0x10),
        BY_LANGUAGE(0x9, English_HasSmallRuby() ? 0x9 : 0x10));
    return 0x1;
}

struct T {
    int w[3];
};

extern "C" {
extern T g_GlyphMap0DtorNode;
extern T g_GlyphMap1DtorNode;
extern T g_GlyphMap2DtorNode;
extern void __record_needed_destruction(T *);
}

void Font_InitStatic(void)
{
    GlyphMap_Ctor(&g_GlyphMap0);
    __record_needed_destruction(&g_GlyphMap0DtorNode);
    GlyphMap_Ctor(&g_GlyphMap1);
    __record_needed_destruction(&g_GlyphMap1DtorNode);
    GlyphMap_Ctor(&g_GlyphMap2);
    __record_needed_destruction(&g_GlyphMap2DtorNode);
}
