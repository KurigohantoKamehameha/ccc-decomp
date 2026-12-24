#include "game/screen_break.h"

extern "C" ScreenBreak g_ScreenBreak;
extern "C" int ScreenBreak_BuildShardMatrices(int);
extern "C" int ScreenBreak_BuildQuadMatrices(int);

extern "C" void ScreenBreak_UpdateMatrices(void)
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
