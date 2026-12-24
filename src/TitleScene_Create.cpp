#include "game/scenes.h"
#include "game/mem_funcs.h"
#include "game/title_scene_funcs.h"
#include "game/title_scene_globals.h"

bool TitleScene_Create(void)
{
    if (!g_TitleScene) {
        struct TitleScene *r = 0;
        struct TitleScene *p = (struct TitleScene *)Mem_New(0x4C);
        if (p) {
            TitleScene_Ctor(p);
            r = p;
        }
        g_TitleScene = r;
    }
    return g_TitleScene != 0;
}
