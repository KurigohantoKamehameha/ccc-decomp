#include "game/info_matrix_funcs.h"

struct O;
typedef void (O::*Fn)();

void InfoMatrix_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
