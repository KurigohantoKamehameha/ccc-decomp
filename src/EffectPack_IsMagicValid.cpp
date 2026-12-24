#include "game/effect_pack_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int EffectPack_IsMagicValid(void *arg0)
{
    signed char temp_a0;

    if (((*(signed char *)((char *)arg0 + 0)) == 0x45) && ((*(signed char *)((char *)arg0 + 1)) == 0x46) &&
        ((temp_a0 = (*(signed char *)((char *)arg0 + 2)), (temp_a0 == 0x43)) || (temp_a0 == 0x50))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
