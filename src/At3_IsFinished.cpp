#include "game/at3_funcs.h"

extern "C" unsigned char g_At3Finished[];

unsigned char At3_IsFinished(int i)
{
    return g_At3Finished[i];
}
