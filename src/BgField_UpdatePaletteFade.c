#include "game/color.h"
#include "game/texture.h"
#include "game/bg_field.h"
#include "game/tex_ref.h"
typedef struct Group { int f00, f04, count; } Group;

typedef struct Entry { int flags; char pad04[0x10]; Group *group; char pad18[0x138]; TexRef *slots; char pad154[0x56C]; } Entry;

Texture *TexRef_GetTexture(TexRef *);
static inline int Alpha(int color) { return color >> 24 & 0xFF; }
void BgField_UpdatePaletteFade(BgField *p)
{
    int i, j, k;
    int from, to;
    if (!p->paletteFadeActive) return;
    if (p->paletteTime >= p->paletteDuration) {
        p->paletteFadeActive = 0;
        return;
    }
    from = p->paletteFrom;
    to = p->paletteTo;
    p->paletteTime++;
    for (i = 0; i < 5; i++) {
        Entry *e = &((Entry *)p->models)[i];
        if (e && e->flags & 1) {
            Group *group = e->group;
            TexRef *slots = e->slots;
            if (slots) {
                for (j = 0; j < group->count; j++) {
                    Texture *r = TexRef_GetTexture(&slots[j]);
                    if (r && r->f4) {
                        Rgba *c = ((Palette *)r->palette)->colors;
                        for (k = 0; k < ((Palette *)r->palette)->count; k++) {
                            c[k].a = (int)((float)(unsigned int)Alpha(from) + (float)(Alpha(to) - Alpha(from)) / (float)p->paletteDuration * (float)p->paletteTime) & 0xFF;
                        }
                    }
                }
            }
        }
    }
}
