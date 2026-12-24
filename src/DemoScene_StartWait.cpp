#include "game/scenes.h"

extern "C" void DemoScene_StartWait(DemoScene *demoScene)
{
    demoScene->step = 10;
}
