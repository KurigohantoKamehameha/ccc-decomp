#include "game/save.h"
#include "game/dead_end.h"
#include "game/game_flags.h"
#include "game/dead_end_funcs.h"
#include "game/game_flow_funcs.h"

extern "C" {
void DeadEnd_Update(DeadEnd *end)
{
    DeadEndParams *s;
    DeadEnd_CallState(((char *)&end->state), end);
    s = &end->params;
    if (s->finished == 1) {
        DeadEnd_Close();
        if (end->kind == 0 || end->kind == 1 || end->kind == 2) {
            g_GameState.flags |= GAME_DEAD_END;
            GameFlow_RequestNext((GameFlow *)GameFlow_Get());
        }
    }
}
}
