#include "game/game_over_funcs.h"
#include "game/pak_funcs.h"

extern "C" char D_08A210E0[];

int GameOver_RequestPack(void)
{
    int r0 = Pak_Request((const char *)(&D_08A210E0), 0, -1, 0, 0);
    return r0;
}
