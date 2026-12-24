#include "game/area_funcs.h"
#include "game/flag_funcs.h"

void Flag_SetJinakoDoorInArea(void *a, int b, int enabled)
{
    Flag_Set(Area_GetSaveIndex((int)a) + b + 0x115D, enabled);
}
