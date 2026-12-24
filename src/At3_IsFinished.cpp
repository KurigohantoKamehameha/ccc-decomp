#include "game/at3_funcs.h"
#include "game/at3_globals.h"

unsigned char At3_IsFinished(int i)
{
    return g_At3Finished[i];
}
