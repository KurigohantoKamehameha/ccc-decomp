#include "game/save.h"

extern "C" void Save_SetObjective(int objective)
{
    g_Save.objective = objective;
}
