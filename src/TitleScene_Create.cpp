#include "game/funcs.h"
#include "game/scenes.h"
extern "C" struct TitleScene *g_TitleScene;
extern "C" void TitleScene_Ctor(struct TitleScene *);

extern "C" bool TitleScene_Create(void)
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
