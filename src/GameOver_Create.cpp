#include "game/funcs.h"
#include "game/scenes.h"
extern "C" struct GameOverScene *g_GameOver;
extern "C" void GameOverScene_Ctor(struct GameOverScene *);

extern "C" bool GameOver_Create(void)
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
