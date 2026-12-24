#include "game/poem_task_funcs.h"

struct O;
typedef void (O::*Fn)();

void PoemTask_CallState(const void *f, PoemTask *poemTask)
{
    if (*((const Fn *)f))
        (((O *)poemTask)->**((const Fn *)f))();
}
