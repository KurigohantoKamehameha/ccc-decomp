#include "game/osioki.h"

extern "C" void SgEntry_GetCharaCode(void *);

extern "C" void Osioki_GetCharaCode(Osioki *osioki, int arg1)
{
    SgEntry_GetCharaCode((*(void **)&osioki->charaId));
}
