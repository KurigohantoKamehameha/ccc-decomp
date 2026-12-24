extern "C" {
#include "game/layout.h"
#include "game/poem_task.h"
}

extern "C" void Layout_Draw(Layout *);

extern "C" void PoemTask_Draw(PoemTask *poemTask)
{
    Layout_Draw(&poemTask->layout);
}
