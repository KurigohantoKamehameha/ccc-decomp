#include "game/scenes.h"
#include "game/demo_scene_funcs.h"
#include "game/mem_funcs.h"
extern "C" struct DemoScene *g_DemoScene;

bool DemoScene_Create(void)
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
