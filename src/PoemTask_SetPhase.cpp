#include "game/poem_task.h"

extern "C" void PoemTask_SetPhase(PoemTask *s, int x)
{
    s->phase = x;
}
