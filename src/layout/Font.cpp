#include "game/file_funcs.h"
#include "game/font_funcs.h"
#include "game/font_globals.h"
#include "game/glyph_map.h"
#include "game/glyph_map_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char D_089BE140[];
extern char D_089BE14C[];
extern char D_089BE158[];
extern char D_089BE164[];
}

struct H {
    int a, b;
    void *h;
};

void Font_LoadGlyphMap(void *hArg, const char *name)
{
    H *h = (H *)hArg;
    h->h = File_Load(name, 0, 0, -1, 0, 0);
}

void Font_SetCellSize(int *p, int a, int b)
{
    p[0] = a;
    p[1] = b;
}

int Font_Init(void)
{
    TexBank_Load((char *)(&D_089BE140), 0x20, 0);
    TexBank_Load((char *)(&D_089BE14C), 0x21, 0);
    Font_LoadGlyphMap((&g_GlyphMap1), (const char *)(&D_089BE158));
    Font_LoadGlyphMap((&g_GlyphMap0), (const char *)(&D_089BE158));
    Font_LoadGlyphMap((&g_GlyphMap2), (const char *)(&D_089BE164));
    Font_SetCellSize((int *)(&g_GlyphMap1), 0x10, 0x10);
    Font_SetCellSize((int *)(&g_GlyphMap0), 0x10, 0x10);
    Font_SetCellSize((int *)(&g_GlyphMap2), 0x9, 0x9);
    return 0x1;
}

struct T {
    int w[3];
};

extern "C" {
extern T D_08A297E0;
extern T D_08A297EC;
extern T D_08A297F8;
extern void __record_needed_destruction(T *);
}

void Font_InitStatic(void)
{
    GlyphMap_Ctor(&g_GlyphMap0);
    __record_needed_destruction(&D_08A297E0);
    GlyphMap_Ctor(&g_GlyphMap1);
    __record_needed_destruction(&D_08A297EC);
    GlyphMap_Ctor(&g_GlyphMap2);
    __record_needed_destruction(&D_08A297F8);
}
