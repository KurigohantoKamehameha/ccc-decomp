#include "game/model.h"

struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; E60* f14; };
struct E24 { int a, b, c; void* fC; int d, e; };

extern "C" E24* Model_GetTextureAt(Model*, int);
extern "C" int Palette_GetFormat(void*);
extern "C" int Model_GetPaletteFormat(Model* o, int i){ int r = -1; E24* e = Model_GetTextureAt(o, i); if (e) r = Palette_GetFormat(e->fC); return r; }
