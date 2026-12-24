#include "game/osioki.h"
#include "game/osioki_funcs.h"
#include "game/sg_entry_funcs.h"

void Osioki_GetCharaCode(Osioki *osioki, int arg1)
{
    SgEntry_GetCharaCode((int)(*(void **)&osioki->charaId));
}
