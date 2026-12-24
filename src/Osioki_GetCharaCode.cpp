#include "game/osioki.h"
#include "game/osioki_funcs.h"
#include "game/sg_entry_funcs.h"

const char *Osioki_GetCharaCode(Osioki *osioki, int arg1)
{
    return SgEntry_GetCharaCode((int)(*(void **)&osioki->charaId));
}
