#include "game/area_funcs.h"
#include "game/var_funcs.h"
#include "game/story_vars.h"

extern "C" {
extern struct {
    int pad0[7];
    int area;
} g_GameState;

int Area_IsStoryPast(void)
{
    int v = Var_Get(VAR_STORY_PROGRESS);
    switch (g_GameState.area) {
    case 0x5A:
        return v >= 0x4BB;
    case 0x5B:
        return v >= 0x50B;
    case 0x5C:
        return v >= 0x7D1;
    case 0x5D:
        return v >= 0x85D;
    case 0x5E:
        return v >= 0x8FD;
    case 0x5F:
        return v >= 0xBB9;
    case 0x60:
        return v >= 0xC8B;
    case 0x61:
        return v >= 0xD53;
    case 0x62:
        return v >= 0xFA1;
    case 0x63:
        return v >= 0x1037;
    case 0x64:
        return v >= 0x109B;
    case 0x65:
        return v >= 0x1389;
    case 0x66:
        return v >= 0x140B;
    case 0x67:
        return v >= 0x145B;
    case 0x68:
    case 0x76:
    case 0x77:
        return v >= 0x14A2;
    case 0x69:
        return v >= 0x17E1;
    case 0x6A:
    case 0x75:
        return v >= 0x18D9;
    case 0x6B:
    case 0x7B:
        return v >= 0x1947;
    default:
        return 0;
    }
}
}
