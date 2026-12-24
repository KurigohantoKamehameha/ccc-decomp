#include "game/color_keys_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
unsigned short ColorKeys_GetBlend(void *arg0)
{
    return (*(unsigned short *)((char *)arg0 + -0x14));
}

#ifdef __cplusplus
}
#endif
