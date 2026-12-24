extern "C" {
#include "game/pad.h"
#include "game/battle_cmd_funcs.h"
}

static inline int Pressed(int v)
{
    int r = 0;
    if (v == 0 || v == 1)
        r = 1;
    return r;
}

unsigned char BattleCmd_IsPressed(int k)
{
    unsigned char r = 0;
    switch (k) {
    case 1:
        r = Pressed(g_Pad.btn[5].pressed);
        break;
    case 2:
        r = Pressed(g_Pad.btn[2].pressed);
        break;
    case 3:
        r = Pressed(g_Pad.btn[3].pressed);
        break;
    }
    return r;
}
