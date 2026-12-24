#include "game/poem_task.h"
#include "game/poem_task_funcs.h"

void PoemTask_SetDone(PoemTask *poemTask)
{
    poemTask->finished = 1;
}
