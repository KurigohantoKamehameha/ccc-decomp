#include "game/my_room_funcs.h"

struct O;
typedef void (O::*Fn)();

void MyRoom_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
}
