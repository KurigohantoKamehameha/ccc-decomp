#include "game/backlog.h"
#include "game/backlog_funcs.h"

void Backlog_ClearFlag(Backlog *s)
{
    s->state = 0;
}
