#include "game/effect.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_list_funcs.h"
#include "game/effect_track_pool_funcs.h"

extern "C" {
void Effect_CreateTracks(Effect *effect)
{
    EffectTrackEntry *list = (EffectTrackEntry *)effect->list;
    EffectTrackEntry *entry = list;
    float *lightPos = 0;
    int hasLight;
    int i;
    if (EffectList_GetLightOffset(entry))
        lightPos = (float *)((char *)effect->data + EffectList_GetLightOffset(list));
    hasLight = 0;
    i = 0;
    while (entry->id != 0x4000) {
        if (i < 0x20) {
            int trackId = EffectTrackPool_New((int)effect->data, (int)entry);
            if (trackId >= 0) {
                effect->trackIds[i] = trackId;
                effect->trackCount++;
            }
            if (entry->hasLight && !hasLight)
                hasLight = 1;
        }
        entry++;
        i++;
    }
    if (hasLight) {
        effect->lights = (EffectLightList *)EffectHeap_New(0xF0);
        if (lightPos) {
            effect->lights->position.x = lightPos[0];
            effect->lights->position.y = lightPos[1];
            effect->lights->position.z = lightPos[2];
        }
    }
}
}
