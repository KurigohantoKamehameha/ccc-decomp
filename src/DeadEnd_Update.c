#include "game/save.h"
#include "game/dead_end.h"
extern void DeadEnd_CallState(void *, DeadEnd *);
extern void DeadEnd_Close(void);
extern int GameFlow_Get(void);
extern void GameFlow_RequestNext(int);
void DeadEnd_Update(DeadEnd *o)
{
    DeadEndParams *s;
    DeadEnd_CallState(((char *)&o->state), o);
    s = &o->params;
    if (s->finished == 1) {
        DeadEnd_Close();
        if (o->kind == 0 || o->kind == 1 || o->kind == 2) {
            g_GameState.flags |= 0x40000000;
            GameFlow_RequestNext(GameFlow_Get());
        }
    }
}
