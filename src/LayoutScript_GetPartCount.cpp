#include "game/layout_funcs.h"

extern "C" int LayoutScript_GetPartCount(Script *script)
{
    return Mob_GetPartCount(script);
}
