#include "game/uv_anim_data.h"

typedef struct Ent { char pad[0x48]; int off; } Ent;
typedef struct Hdr { char pad[8]; int count; int ents; unsigned int flags; } Hdr;

void UvAnimData_Relocate(UvAnimData *o)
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
