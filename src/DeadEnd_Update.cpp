#include "game/save.h"
#include "game/dead_end.h"
#include "game/game_flags.h"

extern "C" {
extern void DeadEnd_CallState(void *, DeadEnd *);
extern void DeadEnd_Close(void);
extern int GameFlow_Get(void);
extern void GameFlow_RequestNext(int);

void DeadEnd_Update(DeadEnd *end)
{
    DeadEndParams *s;
    DeadEnd_CallState(((char *)&end->state), end);
    s = &end->params;
    if (s->finished == 1) {
        DeadEnd_Close();
        if (end->kind == 0 || end->kind == 1 || end->kind == 2) {
            g_GameState.flags |= GAME_DEAD_END;
            GameFlow_RequestNext(GameFlow_Get());
        }
    }
}
}
