#include "game/funcs.h"
#include "game/scenes.h"
extern "C" struct DemoScene *g_DemoScene;
extern "C" void DemoScene_Ctor(struct DemoScene *);

extern "C" bool DemoScene_Create(void)
{
    if (!g_DemoScene) {
        struct DemoScene *r = 0;
        struct DemoScene *p = (struct DemoScene *)Mem_New(0x50);
        if (p) {
            DemoScene_Ctor(p);
            r = p;
        }
        g_DemoScene = r;
    }
    return g_DemoScene != 0;
}
