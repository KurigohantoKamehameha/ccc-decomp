#include "game/save.h"
#include "game/event_res_funcs.h"
#include "game/chara_ids.h"

extern "C" {
void EventRes_ReleaseServantExPak(void *o)
{
    int v = g_Save.servantId == CHARA_ELIZABETH_PARTNER ? g_Save.chosenServantId : g_Save.servantId;
    if (v == 0x11)
        EventRes_ReleasePakById((EventRes *)o, 0x61);
    else if (v == 0x12)
        EventRes_ReleasePakById((EventRes *)o, 0x62);
    else if (v == 0x13)
        EventRes_ReleasePakById((EventRes *)o, 0x63);
    else
        EventRes_ReleasePakById((EventRes *)o, 0x64);
}
}
