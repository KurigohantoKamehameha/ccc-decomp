#include "game/staff_roll_funcs.h"
#include "game/staff_roll_globals.h"

extern "C" char g_StaffRollGlobalDtorNode[];
extern "C" int __record_needed_destruction(void *);

void StaffRoll_StaticInit(void)
{
    g_StaffRollEffectPack = 0;
    __record_needed_destruction((&g_StaffRollGlobalDtorNode));
}
