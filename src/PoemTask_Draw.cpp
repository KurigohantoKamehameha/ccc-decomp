extern "C" {
#include "game/layout.h"
#include "game/poem_task.h"
#include "game/layout_funcs.h"
#include "game/poem_task_funcs.h"
}

void PoemTask_Draw(PoemTask *poemTask)
{
    Layout_Draw(&poemTask->layout);
}
