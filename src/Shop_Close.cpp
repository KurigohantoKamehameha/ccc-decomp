#include "game/save.h"
#include "game/shop.h"
#include "game/game_flags.h"
#include "game/field_funcs.h"
#include "game/shop_funcs.h"
#include "game/shop_globals.h"

extern "C" {

void Shop_Close(void)
{
    if (g_Shop) {
        g_Shop->done = 1;
        g_Shop = 0;
    }
    Field_RunScript(0);
    g_GameState.flags &= ~GAME_SCREEN_OPEN;
}
}
