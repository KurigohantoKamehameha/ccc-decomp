#include "game/palette_anim.h"

struct H { unsigned short format, count; int pad[2]; void* colors; };
struct Src { int pad[3]; H* palette; };

extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" void PaletteAnim_SetTexture(PaletteAnim* o, Src* s){ o->texture = s; o->originalPalette = s->palette->colors; if (s->palette) { H* h = s->palette; unsigned short n = h->count; if (h->format >= 3 && h->format < 4) memcpy(o, h->colors, n << 2); } }
