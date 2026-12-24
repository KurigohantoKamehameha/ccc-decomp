#include "game/game_over_funcs.h"

extern "C" char D_08A210F0[];
extern "C" int Pak_Release(void *);

void GameOver_ReleasePack(void)
{
    GameOver_Unload();
    Pak_Release((&D_08A210F0));
}
