#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"

extern "C" {
void EventRes_ReleaseServantExPak(void *o)
{
    int v = g_Save.servantId == 0x26 ? g_Save.chosenServantId : g_Save.servantId;
    if (v == 0x11)
        EventRes_ReleasePakById(o, 0x61);
    else if (v == 0x12)
        EventRes_ReleasePakById(o, 0x62);
    else if (v == 0x13)
        EventRes_ReleasePakById(o, 0x63);
    else
        EventRes_ReleasePakById(o, 0x64);
}
}
