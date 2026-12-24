#include "game/backlog.h"

extern "C" void Backlog_ClearFlag(Backlog *s)
{
    s->state = 0;
}
