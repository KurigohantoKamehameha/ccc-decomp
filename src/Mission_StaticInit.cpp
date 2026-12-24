#include "game/mission_funcs.h"
#include "game/mission_globals.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_MissionGlobalDtorNode;

void Mission_StaticInit(void)
{
    *((int *)(((signed char *)(&g_MissionText)) + 4)) = (*((int *)(((signed char *)(&g_MissionText)) + 0)) = 0);
    __record_needed_destruction(&g_MissionGlobalDtorNode, (int *)&g_MissionText);
}
}
