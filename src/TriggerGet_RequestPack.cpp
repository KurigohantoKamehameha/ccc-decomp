#include "game/trigger_get.h"
#include "game/load_screen_funcs.h"
#include "game/pak_funcs.h"
#include "game/trigger_get_funcs.h"

extern "C" char D_089BC198[1];

void TriggerGet_RequestPack(TriggerGet *triggerGet)
{
    triggerGet->state = 0;
    triggerGet->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request(D_089BC198, 0, -1, 0, 0);
}
