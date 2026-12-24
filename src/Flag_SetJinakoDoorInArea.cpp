#include "game/funcs.h"
extern "C" int Area_GetSaveIndex(void *);

extern "C" void Flag_SetJinakoDoorInArea(void *a, int b, int enabled)
{
    Flag_Set(Area_GetSaveIndex(a) + b + 0x115D, enabled);
}
