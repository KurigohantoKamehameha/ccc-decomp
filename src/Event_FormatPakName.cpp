#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/event.h"

extern "C" {
extern char D_089BD774[1], D_089BD788[1];
int sprintf(char *buf, const char *fmt, ...);
int EventRes_HasPakId(void *res, int id);

void Event_FormatPakName(Event *e, int kind)
{
    int id = -1;
    int k = kind;
    if (k >= 6 && k < 9) {
        char name[0x80];
        if (g_Save.playerId == 0) {
            sprintf(name, D_089BD774, kind, g_Save.playerOutfit);
            if (kind == 6)
                id = g_Save.playerOutfit + 1;
            else if (kind == 7)
                id = g_Save.playerOutfit + 5;
            else if (kind == 8)
                id = g_Save.playerOutfit + 9;
        } else {
            sprintf(name, D_089BD788, kind, g_Save.playerOutfit);
            if (kind == 6)
                id = g_Save.playerOutfit + 0xD;
            else if (kind == 7)
                id = g_Save.playerOutfit + 0x11;
            else if (kind == 8)
                id = g_Save.playerOutfit + 0x15;
        }
        if (EventRes_HasPakId(e->res, id) == 0) {
            EventRes_RequestPak(e->res, name, id, 0, 0);
            e->state = 1;
        }
    }
}
}
