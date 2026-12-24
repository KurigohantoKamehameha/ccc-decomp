#include "game/save.h"
#include "game/name_entry.h"
#include "game/game_flags.h"
extern "C" NameEntry *g_NameEntry;

extern "C" void NameEntry_Close(void)
{
    if (g_NameEntry) {
        g_NameEntry->done = 1;
        g_NameEntry = 0;
    }
    g_GameState.flags &= ~GAME_SCREEN_OPEN;
}
