#include "game/progress_funcs.h"

struct O;
typedef void (O::*Fn)();

void Progress_CallState(const Progress *progress, Progress *progress2)
{
    if (*((const Fn *)progress))
        (((O *)progress2)->**((const Fn *)progress))();
}
