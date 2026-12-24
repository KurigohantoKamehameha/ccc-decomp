#include "game/actor_funcs.h"
#include "game/battle_unit_funcs.h"

void BattleUnit_DrawShadow(int p0)
{
    if (p0 == 0) {
        return;
    }
    Actor_DrawBlobShadow((Actor *)p0, 1, 0.0f);
}
