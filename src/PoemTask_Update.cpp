#include "game/screen_state.h"
extern "C" {
#include "game/layout.h"
#include "game/poem_task.h"
#include "game/layout_funcs.h"
#include "game/poem_funcs.h"
#include "game/poem_task_funcs.h"
}

struct M {
    int x;
};

extern "C" const ScreenStateFunc D_089BD5C8;

void PoemTask_Update(PoemTask *poemTask)
{
    M *m = ((M *)&poemTask->state);
    PoemTask_CallState(m, poemTask);
    if (PoemTask_IsState((ScreenState *)m, D_089BD5C8))
        Layout_Update(&poemTask->layout);
    if (poemTask->finished == 1)
        Poem_Close();
}
