#include "game/story_funcs.h"
#include "game/var_funcs.h"
#include "game/story_vars.h"

#ifdef __cplusplus
extern "C" {
#endif

bool Story_IsEarly(void)
{
    bool early = true;
    if (Var_Get(VAR_STORY_PROGRESS) >= 0x11DA)
        early = false;
    return early;
}

#ifdef __cplusplus
}
#endif
