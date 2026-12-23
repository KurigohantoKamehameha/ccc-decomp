#include "game/palette_anim.h"

struct H { unsigned short h0, h2; int pad[2]; void* fC; };
struct Src { int pad[3]; H* fC; };

extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" void PaletteAnim_SetTexture(PaletteAnim* o, Src* s){ o->texture = s; o->originalPalette = s->fC->fC; if (s->fC) { H* h = s->fC; unsigned short n = h->h2; if (h->h0 >= 3 && h->h0 < 4) memcpy(o, h->fC, n << 2); } }
