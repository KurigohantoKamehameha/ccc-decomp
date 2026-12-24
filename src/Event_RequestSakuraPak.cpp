#include "game/funcs.h"
#include "game/protos.h"
#include "game/event.h"

extern "C" {
extern char D_089BD79C[1];
int sprintf(char *buf, const char *fmt, ...);
int EventRes_HasPakId(void *res, int id);

void Event_RequestSakuraPak(Event *e, int kind)
{
    int id = -1;
    int k = kind;
    if (k >= 6 && k < 9) {
        char name[0x80];
        sprintf(name, D_089BD79C, kind, Var_Get(0xD));
        if (kind == 6)
            id = Var_Get(0xD) + 0x55;
        else if (kind == 7)
            id = Var_Get(0xD) + 0x59;
        else if (kind == 8)
            id = Var_Get(0xD) + 0x5D;
        if (EventRes_HasPakId(e->res, id) == 0) {
            EventRes_RequestPak(e->res, name, id, 0, 0);
            e->state = 1;
        }
    }
}
}
