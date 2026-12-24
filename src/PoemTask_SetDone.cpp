#include "game/poem_task.h"

extern "C" void PoemTask_SetDone(PoemTask *poemTask)
{
    poemTask->finished = 1;
}
