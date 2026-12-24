#include "game/screen_break.h"
#include "game/screen_break_funcs.h"
#include "game/screen_break_globals.h"

void ScreenBreak_UpdateMatrices(void)
{
    if (!(g_ScreenBreak.kind > 0)) {
        if (!(g_ScreenBreak.kind < 0)) {
            ScreenBreak_BuildQuadMatrices(g_ScreenBreak.kind);
            return;
        }
        return;
    }
    if (!((g_ScreenBreak.kind < 2) == 0)) {
        ScreenBreak_BuildShardMatrices((g_ScreenBreak.kind < 2));
        return;
    }
    return;
}
