#include "game/trigger_use.h"
#include "game/load_screen_funcs.h"
#include "game/pak_funcs.h"
#include "game/trigger_use_funcs.h"

extern "C" char D_089BC270[1];

void TriggerUse_RequestPack(TriggerUse *triggerUse)
{
    triggerUse->state = 0;
    triggerUse->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request(D_089BC270, 0, -1, 0, 0);
}
