#include "game/bg_field_model.h"
#include "game/color.h"
#include "game/texture.h"
#include "game/bg_field.h"
#include "game/tex_ref.h"

extern "C" {
typedef struct Group {
    int f00, f04, count;
} Group;

Texture *TexRef_GetTexture(TexRef *);

static inline int Alpha(int color)
{
    return color >> 24 & 0xFF;
}

void BgField_UpdatePaletteFade(BgField *p)
{
    int i, j, k;
    int from, to;
    if (!p->paletteFadeActive)
        return;
    if (p->paletteTime >= p->paletteDuration) {
        p->paletteFadeActive = 0;
        return;
    }
    from = p->paletteFrom;
    to = p->paletteTo;
    p->paletteTime++;
    for (i = 0; i < 5; i++) {
        BgFieldModel *e = &((BgFieldModel *)p->models)[i];
        if (e && ((int)e->flags) & 1) {
            Group *group = ((Group *)e->model.data);
            TexRef *slots = ((TexRef *)e->model.textures);
            if (slots) {
                for (j = 0; j < group->count; j++) {
                    Texture *r = TexRef_GetTexture(&slots[j]);
                    if (r && r->paletteCount) {
                        Rgba *c = (Rgba *)(((Palette *)r->palette)->colors);
                        for (k = 0; k < ((Palette *)r->palette)->count; k++) {
                            c[k].a = (int)((float)(unsigned int)Alpha(from) + (float)(Alpha(to) - Alpha(from)) /
                                                                                  (float)p->paletteDuration *
                                                                                  (float)p->paletteTime) &
                                     0xFF;
                        }
                    }
                }
            }
        }
    }
}
}
