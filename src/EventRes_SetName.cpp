#include "game/event_file.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/event_res_globals.h"

extern "C" {

void EventRes_SetName(void *owner, EventFile *entry, const char *name, unsigned char type, int value)
{
    memset(entry->name, 0, sizeof(entry->name));
    sprintf(entry->name, D_089BD720, name);
    entry->deferred = type;
    entry->id = value;
}
}
