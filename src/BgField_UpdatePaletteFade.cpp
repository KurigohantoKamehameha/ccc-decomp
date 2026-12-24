#include "game/bg_field_model.h"
#include "game/color.h"
#include "game/texture.h"
#include "game/bg_field.h"
#include "game/tex_ref.h"
#include "game/bg_field_funcs.h"
#include "game/tex_ref_funcs.h"

extern "C" {
typedef struct Group {
    int f00, f04, count;
} Group;

static inline int Alpha(int color)
{
    return color >> 24 & 0xFF;
}

void BgField_UpdatePaletteFade(BgField *bgField)
{
    int i, j, k;
    int from, to;
    if (!bgField->paletteFadeActive)
        return;
    if (bgField->paletteTime >= bgField->paletteDuration) {
        bgField->paletteFadeActive = 0;
        return;
    }
    from = bgField->paletteFrom;
    to = bgField->paletteTo;
    bgField->paletteTime++;
    for (i = 0; i < 5; i++) {
        BgFieldModel *e = &((BgFieldModel *)bgField->models)[i];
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
                                                                                  (float)bgField->paletteDuration *
                                                                                  (float)bgField->paletteTime) &
                                     0xFF;
                        }
                    }
                }
            }
        }
    }
}
}
