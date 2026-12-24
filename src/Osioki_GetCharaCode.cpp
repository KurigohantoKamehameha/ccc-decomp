#include "game/osioki.h"

extern "C" void SgEntry_GetCharaCode(void *);

extern "C" void Osioki_GetCharaCode(Osioki *osioki)
{
    SgEntry_GetCharaCode((*(void **)&osioki->charaId));
}
