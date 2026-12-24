#include "game/scenes.h"
#include "game/game_over_funcs.h"
#include "game/game_over_scene_funcs.h"
#include "game/mem_funcs.h"
extern "C" struct GameOverScene *g_GameOver;

bool GameOver_Create(void)
{
    if (!g_GameOver) {
        struct GameOverScene *r = 0;
        struct GameOverScene *p = (struct GameOverScene *)Mem_New(0x48);
        if (p) {
            GameOverScene_Ctor(p);
            r = p;
        }
        g_GameOver = r;
    }
    return g_GameOver != 0;
}
