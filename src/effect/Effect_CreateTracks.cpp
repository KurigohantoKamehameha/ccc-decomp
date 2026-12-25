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
    E *entry = list;
    float *lightPos = 0;
    int hasLight;
    int i;
    if (EffectList_GetLightOffset(entry))
        lightPos = (float *)(effect->data + EffectList_GetLightOffset(list));
    hasLight = 0;
    i = 0;
    while (entry->id != 0x4000) {
        if (i < 0x20) {
            int trackId = EffectTrackPool_New((int)effect->data, (int)entry);
            if (trackId >= 0) {
                effect->slot[i] = trackId;
                effect->count++;
            }
            if (entry->flag && !hasLight)
                hasLight = 1;
        }
        entry++;
        i++;
    }
    if (hasLight) {
        effect->pos = (float *)EffectHeap_New(0xF0);
        if (lightPos) {
            effect->pos[0] = lightPos[0];
            effect->pos[1] = lightPos[1];
            effect->pos[2] = lightPos[2];
        }
    }
}
}
