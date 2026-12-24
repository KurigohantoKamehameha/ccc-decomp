#include "game/anim_timing.h"
#include "game/uv_anim_data.h"
#include "game/uv_anim_data_funcs.h"

extern "C" {
typedef struct Ent {
    char pad[0x48];
    int off;
} Ent;

void UvAnimData_Relocate(UvAnimData *uvAnimData)
{
    if (!(((AnimTiming *)uvAnimData->data)->flags & 1)) {
        Ent *e;
        int i;
        int p = 0;
        if (((AnimTiming *)uvAnimData->data)->tracks)
            p = (int)((AnimTiming *)uvAnimData->data)->tracks + (int)&((AnimTiming *)uvAnimData->data)->tracks;
        ((AnimTiming *)uvAnimData->data)->tracks = (void *)p;
        e = (Ent *)((AnimTiming *)uvAnimData->data)->tracks;
        for (i = 0; i < ((AnimTiming *)uvAnimData->data)->trackCount; i++) {
            int q = 0;
            if (e[i].off)
                q = e[i].off + (int)&e[i].off;
            e[i].off = q;
        }
        ((AnimTiming *)uvAnimData->data)->flags |= 1;
    }
}
}
