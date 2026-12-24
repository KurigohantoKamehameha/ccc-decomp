#include "game/save.h"
#include "game/area_funcs.h"

extern "C" {
int Area_AllowsAiRules(void)
{
    switch (g_GameState.area) {
    case 0x3C:
    case 0x45:
    case 0x6C:
    case 0x6D:
        return 0;
    }
    return 1;
}
}
