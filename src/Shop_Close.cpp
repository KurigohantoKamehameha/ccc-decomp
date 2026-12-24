#include "game/save.h"
#include "game/shop.h"
#include "game/game_flags.h"

extern "C" {
extern Shop *g_Shop;
extern void Field_RunScript(int);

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
