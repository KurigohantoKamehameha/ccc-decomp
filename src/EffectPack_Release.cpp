#include "game/effect_pack.h"

extern "C" {
typedef struct P {
    int a;
    int b;
} P;

void EffectHeap_Free(void *);
void EffectTexture_Delete(void *);
void EffectModel_Delete(void *);
void EffectPack_Clear(EffectPack *);
void Slot_StopById(EffectPack *);

void EffectPack_Release(EffectPack *effectPack)
{
    int i;
    for (i = 0; i < effectPack->effectCount; i++)
        EffectHeap_Free(&((P *)effectPack->effects)[i]);
    effectPack->effects = (void *)0;
    for (i = effectPack->textureCount - 1; i >= 0; i--) {
        EffectTexture_Delete(((void **)effectPack->textures)[i]);
        ((void **)effectPack->textures)[i] = 0;
    }
    EffectHeap_Free((void **)effectPack->textures);
    effectPack->textures = (void *)0;
    for (i = effectPack->modelCount - 1; i >= 0; i--) {
        EffectModel_Delete(((void **)effectPack->models)[i]);
        ((void **)effectPack->models)[i] = 0;
    }
    EffectHeap_Free((void **)effectPack->models);
    effectPack->models = (void *)0;
    EffectPack_Clear(effectPack);
    Slot_StopById(effectPack);
}
}
