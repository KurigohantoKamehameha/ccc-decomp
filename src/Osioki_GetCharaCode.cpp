#include "game/osioki.h"

extern "C" void SgEntry_GetCharaCode(void*);
extern "C" void Osioki_GetCharaCode(Osioki* s){ SgEntry_GetCharaCode((*(void * *)&s->charaId)); }
