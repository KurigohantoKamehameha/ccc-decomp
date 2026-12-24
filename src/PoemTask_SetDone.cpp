#include "game/poem_task.h"

extern "C" void PoemTask_SetDone(PoemTask *s)
{
    s->finished = 1;
}
