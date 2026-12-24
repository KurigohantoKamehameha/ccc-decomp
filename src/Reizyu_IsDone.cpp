#include "game/reizyu_funcs.h"

extern "C" int g_Reizyu;

int Reizyu_IsDone(void)
{
    return g_Reizyu;
}
