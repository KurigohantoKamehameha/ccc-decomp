#include "game/color_anim.h"

typedef struct Ent { char pad[0x2C]; int off; } Ent;
typedef struct Hdr { char pad[8]; int count; int ents; unsigned int flags; } Hdr;

void ColorAnim_Relocate(ColorAnim *o)
{
    if (!(((Hdr *)o->data)->flags & 1)) {
        Ent *e;
        int i;
        int p = 0;
        if (((Hdr *)o->data)->ents) p = ((Hdr *)o->data)->ents + (int)&((Hdr *)o->data)->ents;
        ((Hdr *)o->data)->ents = p;
        e = (Ent *)((Hdr *)o->data)->ents;
        for (i = 0; i < ((Hdr *)o->data)->count; i++) {
            int q = 0;
            if (e[i].off) q = e[i].off + (int)&e[i].off;
            e[i].off = q;
        }
        ((Hdr *)o->data)->flags |= 1;
    }
}
