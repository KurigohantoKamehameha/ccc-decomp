extern "C" {
#include "game/layout.h"
#include "game/poem_task.h"
}

struct M {
    int x;
};

extern "C" void PoemTask_CallState(M *, PoemTask *);
extern "C" int PoemTask_IsState(M *, const char *);
extern "C" char D_089BD5C8[1];
extern "C" void Layout_Update(Layout *);
extern "C" void Poem_Close(void);

extern "C" void PoemTask_Update(PoemTask *poemTask)
{
    M *m = ((M *)&poemTask->state);
    PoemTask_CallState(m, poemTask);
    if (PoemTask_IsState(m, D_089BD5C8))
        Layout_Update(&poemTask->layout);
    if (poemTask->finished == 1)
        Poem_Close();
}
