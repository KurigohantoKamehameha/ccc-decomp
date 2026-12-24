#include "game/texture_keys_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
unsigned short TextureKeys_GetUvOffset(char *arg0Arg)
{
    void *arg0 = (void *)arg0Arg;
    return (*(unsigned short *)((char *)arg0 + -4));
}

#ifdef __cplusplus
}
#endif
