#include "game/beginning.h"
#include "game/beginning_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/pak_funcs.h"

extern "C" char D_089BC3E0[1];

void Beginning_RequestPack(Beginning *s)
{
    s->state = 0;
    s->step = 0xA;
    LoadScreen_SetMode(1);
    Pak_Request(D_089BC3E0, 0, -1, 0, 0);
}
