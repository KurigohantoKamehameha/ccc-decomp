#include "game/layout.h"
#include "game/osioki.h"

extern "C" int Layout_PlayMotion(Layout *, int, int, int);

extern "C" int Osioki_PlayMotion14(Osioki *osioki)
{
    int result = Layout_PlayMotion((Layout *)((char *)&osioki->hpLayout), 0xE, 1, 0);
    return result;
}
