#include "game/anim_timing.h"
#include "game/color_anim.h"

extern "C" {
typedef struct Ent {
    char pad[0x2C];
    int off;
} Ent;

void ColorAnim_Relocate(ColorAnim *o)
{
    if (!(((AnimTiming *)o->data)->flags & 1)) {
        Ent *e;
        int i;
        int p = 0;
        if (((AnimTiming *)o->data)->tracks)
            p = (int)((AnimTiming *)o->data)->tracks + (int)&((AnimTiming *)o->data)->tracks;
        ((AnimTiming *)o->data)->tracks = (void *)p;
        e = (Ent *)((AnimTiming *)o->data)->tracks;
        for (i = 0; i < ((AnimTiming *)o->data)->trackCount; i++) {
            int q = 0;
            if (e[i].off)
                q = e[i].off + (int)&e[i].off;
            e[i].off = q;
        }
        ((AnimTiming *)o->data)->flags |= 1;
    }
}
}
