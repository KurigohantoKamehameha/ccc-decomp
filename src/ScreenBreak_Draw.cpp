#include "game/screen_break.h"

extern "C" ScreenBreak g_ScreenBreak;
extern "C" int ScreenBreak_DrawShards(int);
extern "C" int ScreenBreak_DrawQuads(int);

extern "C" void ScreenBreak_Draw(void)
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
