#include "game/sound_funcs.h"

extern "C" int At3_GetState(int);

int Sound_GetAt3State(int a)
{
    return At3_GetState(a);
}
