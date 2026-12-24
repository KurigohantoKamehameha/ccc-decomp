#include "game/name_entry_funcs.h"

struct O;
typedef void (O::*Fn)();

void NameEntry_CallState(const void *f, NameEntry *nameEntry)
{
    if (*((const Fn *)f))
        (((O *)nameEntry)->**((const Fn *)f))();
}
