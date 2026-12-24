#include "game/title_state_funcs.h"

extern "C" int TitleScene_Close(int, int, int, int);

void TitleState_Close(int a, int b, int c, int d)
{
    TitleScene_Close(a, b, c, d);
}
