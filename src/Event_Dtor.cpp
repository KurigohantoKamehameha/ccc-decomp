#include "game/event_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_funcs.h"

void Event_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    Script_Dtor((p0 + 224), 0x2);
    if ((p1 & 0x1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
    return;
}
