#include "game/story_funcs.h"
#include "game/var_funcs.h"
#include "game/story_vars.h"

#ifdef __cplusplus
extern "C" {
#endif

int Story_IsEarly(void)
{
    int early = 1;
    if ((int)Var_Get(VAR_STORY_PROGRESS) >= 0x11DA)
        early = 0;
    return early;
}

#ifdef __cplusplus
}
#endif
