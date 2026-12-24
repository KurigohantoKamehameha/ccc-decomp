#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/var_funcs.h"
#include "game/story_vars.h"

extern "C" {
extern char D_089BD79C[1];

void Event_RequestSakuraPak(Event *e, int kind)
{
    int id = -1;
    int k = kind;
    if (k >= 6 && k < 9) {
        char name[0x80];
        sprintf(name, D_089BD79C, kind, Var_Get(VAR_SAKURA_COSTUME));
        if (kind == 6)
            id = Var_Get(VAR_SAKURA_COSTUME) + 0x55;
        else if (kind == 7)
            id = Var_Get(VAR_SAKURA_COSTUME) + 0x59;
        else if (kind == 8)
            id = Var_Get(VAR_SAKURA_COSTUME) + 0x5D;
        if (EventRes_HasPakId(e->res, id) == 0) {
            EventRes_RequestPak(e->res, name, id, 0, 0);
            e->state = 1;
        }
    }
}
}
