#include "game/poem_task.h"

extern "C" void PoemTask_SetPhase(PoemTask *poemTask, int x)
{
    poemTask->phase = x;
}
