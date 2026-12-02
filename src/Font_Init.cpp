extern "C" char D_089BE140[];
extern "C" char D_089BE14C[];
extern "C" char D_08B69B38[];
extern "C" char D_089BE158[];
extern "C" char D_08B69B28[];
extern "C" char D_08B69B48[];
extern "C" char D_089BE164[];
extern "C" int TexBank_Load(void*, int, int);
extern "C" int Font_LoadGlyphMap(void*, void*);
extern "C" int Font_SetCellSize(void*, int, int);
extern "C" int Font_Init(void){ TexBank_Load((&D_089BE140), 0x20, 0); TexBank_Load((&D_089BE14C), 0x21, 0); Font_LoadGlyphMap((&D_08B69B38), (&D_089BE158)); Font_LoadGlyphMap((&D_08B69B28), (&D_089BE158)); Font_LoadGlyphMap((&D_08B69B48), (&D_089BE164)); Font_SetCellSize((&D_08B69B38), 0x10, 0x10); Font_SetCellSize((&D_08B69B28), 0x10, 0x10); Font_SetCellSize((&D_08B69B48), 0x9, 0x9); return 0x1; }
