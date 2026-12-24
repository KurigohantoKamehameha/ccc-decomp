#include "game/screen_break.h"
#include "game/screen_break_funcs.h"
#include "game/screen_break_globals.h"

void ScreenBreak_Draw(void)
{
    if (!(g_ScreenBreak.kind > 0)) {
        if (!(g_ScreenBreak.kind < 0)) {
            ScreenBreak_DrawQuads(g_ScreenBreak.kind);
            return;
        }
        return;
    }
    if (!((g_ScreenBreak.kind < 2) == 0)) {
        ScreenBreak_DrawShards((g_ScreenBreak.kind < 2));
        return;
    }
    return;
}
