#include "game/anim_timing.h"
#include "game/color_anim.h"
#include "game/color_anim_funcs.h"

extern "C" {
typedef struct Ent {
    char pad[0x2C];
    int off;
} Ent;

void ColorAnim_Relocate(ColorAnim *colorAnim)
{
    if (!(((AnimTiming *)colorAnim->data)->flags & 1)) {
        Ent *e;
        int i;
        int p = 0;
        if (((AnimTiming *)colorAnim->data)->tracks)
            p = (int)((AnimTiming *)colorAnim->data)->tracks + (int)&((AnimTiming *)colorAnim->data)->tracks;
        ((AnimTiming *)colorAnim->data)->tracks = (void *)p;
        e = (Ent *)((AnimTiming *)colorAnim->data)->tracks;
        for (i = 0; i < ((AnimTiming *)colorAnim->data)->trackCount; i++) {
            int q = 0;
            if (e[i].off)
                q = e[i].off + (int)&e[i].off;
            e[i].off = q;
        }
        ((AnimTiming *)colorAnim->data)->flags |= 1;
    }
}
}
