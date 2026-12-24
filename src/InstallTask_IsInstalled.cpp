#include "game/install.h"
struct W { char pad[0x44]; void* vt; Install m48; char p2[0x2C8]; unsigned char b314; };
extern "C" void Install_IsInstalled(Install*);
extern "C" void InstallTask_IsInstalled(W* w){ Install_IsInstalled(&w->m48); }
