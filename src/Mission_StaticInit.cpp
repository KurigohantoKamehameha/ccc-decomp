#include "game/mission_funcs.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_MissionGlobalDtorNode;
extern int g_MissionText;

void Mission_StaticInit(void)
{
    *((int *)(((signed char *)(&g_MissionText)) + 4)) = (*((int *)(((signed char *)(&g_MissionText)) + 0)) = 0);
    __record_needed_destruction(&g_MissionGlobalDtorNode, &g_MissionText);
}
}
