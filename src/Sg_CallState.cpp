#include "game/sg_funcs.h"

struct O;
typedef void (O::*Fn)();

void Sg_CallState(const void *f, Sg *sg)
{
    if (*((const Fn *)f))
        (((O *)sg)->**((const Fn *)f))();
}
