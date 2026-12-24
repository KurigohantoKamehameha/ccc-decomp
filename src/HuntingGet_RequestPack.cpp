#include "game/hunting_get.h"
#include "game/hunting_get_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
extern char D_089BC030[1], D_089BC044[1];

void HuntingGet_RequestPack(HuntingGet *huntingGet)
{
    huntingGet->phase = 0;
    huntingGet->step = 10;
    LoadScreen_SetMode(0);
    if (huntingGet->state < 2) {
        if (huntingGet->state >= 0)
            Pak_Request(D_089BC030, 0, -1, 0, 0);
    } else if (huntingGet->state < 4)
        Pak_Request(D_089BC044, 0, -1, 0, 0);
}
}
