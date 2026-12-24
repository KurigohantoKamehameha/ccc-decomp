#include "game/game_over_funcs.h"
#include "game/pak_funcs.h"

extern "C" char D_08A210E0[];

void GameOver_RequestPack(void)
{
    Pak_Request((const char *)(&D_08A210E0), 0, -1, 0, 0);
}
