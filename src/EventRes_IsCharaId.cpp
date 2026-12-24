#include "game/event_res_funcs.h"

extern "C" {
extern int EventRes_IsCharaId(EventRes *eventRes, int x)
{
    int r = 0;
    int new_var;
    new_var = x;
    if ((new_var >= 0) && (new_var < 0x61)) {
        r = 1;
    }
    return r;
}
}
