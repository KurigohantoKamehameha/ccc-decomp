struct Q { char pad[0xC]; int colors; };
struct E { char pad[0xC]; Q *palette; };
extern "C" int Model_GetTextureCount(void *); extern "C" E *Model_GetTexture(void *, int); extern "C" int Model_GetPaletteKind(void *, int); extern "C" int Model_GetPaletteFormat(void *, int);
extern "C" void Palette_ToSepia(int, int, int);
extern "C" void Model_MakePaletteSepia(void *m, int i){ int n = Model_GetTextureCount(m); if (i >= 0 && i < n) { E *e = Model_GetTexture(m, i); if (e && e->palette) { int a = Model_GetPaletteKind(m, i); Palette_ToSepia(a, Model_GetPaletteFormat(m, i), e->palette->colors); } } }
