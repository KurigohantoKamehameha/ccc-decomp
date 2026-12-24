#include "game/layout.h"
#include "game/osioki.h"
#include "game/layout_funcs.h"
#include "game/osioki_funcs.h"

void Osioki_PlayMotion14(Osioki *osioki)
{
    Layout_PlayMotion((Layout *)((char *)&osioki->hpLayout), 0xE, 1, 0);
}
