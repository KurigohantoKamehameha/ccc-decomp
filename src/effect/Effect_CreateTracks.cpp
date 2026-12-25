#include "game/effect_heap_funcs.h"
#include "game/effect_list_funcs.h"
#include "game/effect_track_pool_funcs.h"

extern "C" {
typedef struct E {
    unsigned short id;
    unsigned short p2;
    unsigned short flag;
} E;

typedef struct Effect {
    char *data;
    E *list;
    char p8[0x8A];
    short slot[0x20];
    unsigned char count;
    char pD3;
    char pD4[4];
    float *pos;
} Effect;

void Effect_CreateTracks(Effect *effect)
{
    E *list = effect->list;
    E *e = list;
    float *src = 0;
    int any;
    int i;
    if (EffectList_GetLightOffset(e))
        src = (float *)(effect->data + EffectList_GetLightOffset(list));
    any = 0;
    i = 0;
    while (e->id != 0x4000) {
        if (i < 0x20) {
            int r = EffectTrackPool_New((int)effect->data, (int)e);
            if (r >= 0) {
                effect->slot[i] = r;
                effect->count++;
            }
            if (e->flag && !any)
                any = 1;
        }
        e++;
        i++;
    }
    if (any) {
        effect->pos = (float *)EffectHeap_New(0xF0);
        if (src) {
            effect->pos[0] = src[0];
            effect->pos[1] = src[1];
            effect->pos[2] = src[2];
        }
    }
}
}
