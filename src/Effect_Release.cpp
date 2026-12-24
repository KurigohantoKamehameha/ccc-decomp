#include "game/effect_funcs.h"
#include "game/effect_handle_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_ref_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Effect_Release(Effect *effect)
{
    unsigned short temp_a0;
    void *temp_s1;

    EffectHandle_Free((*(int *)((char *)effect + 0x100)));
    (*(int *)((char *)effect + 0x100)) = 0;
    EffectHandle_Free((*(int *)((char *)effect + 0xFC)));
    (*(int *)((char *)effect + 0xFC)) = 0;
    EffectHandle_Free((*(int *)((char *)effect + 0xF8)));
    (*(int *)((char *)effect + 0xF8)) = 0;
    if ((*(int *)((char *)effect + 0)) != 0) {
        temp_s1 = (*(void **)((char *)effect + 8));
        if ((int)(*(unsigned char *)((char *)effect + 0xD2)) > 0) {
            Effect_FreeTracks(effect);
        }
        temp_a0 = (*(unsigned short *)((char *)temp_s1 + 0x1C));
        if ((int)temp_a0 > 0) {
            (*(unsigned short *)((char *)temp_s1 + 0x1C)) = (unsigned short)(temp_a0 - 1);
        }
        EffectPack_ReleaseIfUnused((EffectPack *)temp_s1);
        EffectRef_Clear(effect);
    }
}

#ifdef __cplusplus
}
#endif
