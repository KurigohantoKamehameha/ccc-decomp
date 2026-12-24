#include "game/font_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" char D_089BE140[];
extern "C" char D_089BE14C[];
extern "C" char g_GlyphMap1[];
extern "C" char D_089BE158[];
extern "C" char g_GlyphMap0[];
extern "C" char g_GlyphMap2[];
extern "C" char D_089BE164[];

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
