#include "game/save.h"
struct S1 { char pad0[0x84]; int f84; };
extern "C" void Save_SetObjective(int objective)
{
    g_Save.objective = objective;
}
