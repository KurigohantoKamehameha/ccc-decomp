#include "game/effect_list_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
unsigned short EffectList_GetLightOffset(void *arg0)
{
    return (*(unsigned short *)((char *)arg0 + -2));
}

#ifdef __cplusplus
}
#endif
