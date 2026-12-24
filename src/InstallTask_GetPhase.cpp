#include "game/install.h"
struct W { char pad[0x44]; void* vt; Install m48; char p2[0x2C8]; unsigned char b314; };
extern "C" void Install_GetPhase(Install*);
extern "C" void InstallTask_GetPhase(W* w){ Install_GetPhase(&w->m48); }
