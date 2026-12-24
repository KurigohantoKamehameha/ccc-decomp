#include "game/game_over_funcs.h"

extern "C" char D_08A210F0[];
extern "C" int Pak_Release(void *);

int GameOver_ReleasePack(void)
{
    GameOver_Unload();
    int r1 = Pak_Release((&D_08A210F0));
    return r1;
}
