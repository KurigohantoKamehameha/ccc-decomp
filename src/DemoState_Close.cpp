#include "game/demo_state_funcs.h"

extern "C" int DemoScene_Close(int, int, int, int);

void DemoState_Close(int a, int b, int c, int d)
{
    DemoScene_Close(a, b, c, d);
}
