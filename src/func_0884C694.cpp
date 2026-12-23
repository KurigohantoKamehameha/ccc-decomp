#include "game/battle.h"

extern "C" int func_0884C694(void)
{
    Battle *battle = Battle_Get();
    if (!battle) return 0;
    return battle->hud;
}
