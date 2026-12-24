#include "game/save.h"
#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/chara_ids.h"

extern "C" {
extern char D_089BD7B0[1], D_089BD7C4[1], D_089BD7D8[1], D_089BD7EC[1];

void Event_RequestServantExPak(Event *o, int lvl)
{
    char buf[128];
    Save *sv;
    int area;
    int id;
    int i;
    memset(buf, 0, 0x80);
    sv = &g_Save;
    if (sv->servantId == CHARA_ELIZABETH_PARTNER)
        area = sv->chosenServantId;
    else
        area = sv->servantId;
    if (area == 0x11) {
        sprintf(buf, D_089BD7B0, lvl);
        id = 0x61;
    } else if (area == 0x12) {
        sprintf(buf, D_089BD7C4, lvl);
        id = 0x62;
    } else if (area == 0x13) {
        sprintf(buf, D_089BD7D8, lvl);
        id = 0x63;
    } else {
        sprintf(buf, D_089BD7EC, lvl);
        id = 0x64;
    }
    EventRes_RequestPak(o->res, buf, id, 1, 0);
    for (i = 0; i < 0x3C; i++) {
        int k = i + 0x19;
        if (EventRes_HasPakId(o->res, k) == 0)
            continue;
        k = EventRes_GetServantPakGroup(o->res, k);
        if (k == -1)
            continue;
        if (lvl != sv->chosenServantCostume)
            Event_RequestCharaPak(o, k, 1, lvl, 0);
    }
    o->state = 2;
}
}
