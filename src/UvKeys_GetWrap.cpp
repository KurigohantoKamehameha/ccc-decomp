#include "game/uv_keys_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
unsigned short UvKeys_GetWrap(char *arg0Arg)
{
    void *arg0 = (void *)arg0Arg;
    return (*(unsigned short *)((char *)arg0 + -2));
}

#ifdef __cplusplus
}
#endif
