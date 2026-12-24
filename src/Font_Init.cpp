extern "C" char D_089BE140[];
extern "C" char D_089BE14C[];
extern "C" char g_GlyphMap1[];
extern "C" char D_089BE158[];
extern "C" char g_GlyphMap0[];
extern "C" char g_GlyphMap2[];
extern "C" char D_089BE164[];
extern "C" int TexBank_Load(void *, int, int);
extern "C" int Font_LoadGlyphMap(void *, void *);
extern "C" int Font_SetCellSize(void *, int, int);

extern "C" int Font_Init(void)
{
    TexBank_Load((&D_089BE140), 0x20, 0);
    TexBank_Load((&D_089BE14C), 0x21, 0);
    Font_LoadGlyphMap((&g_GlyphMap1), (&D_089BE158));
    Font_LoadGlyphMap((&g_GlyphMap0), (&D_089BE158));
    Font_LoadGlyphMap((&g_GlyphMap2), (&D_089BE164));
    Font_SetCellSize((&g_GlyphMap1), 0x10, 0x10);
    Font_SetCellSize((&g_GlyphMap0), 0x10, 0x10);
    Font_SetCellSize((&g_GlyphMap2), 0x9, 0x9);
    return 0x1;
}
