#include "game/funcs.h"
#include "game/protos.h"
#include "game/install_notice.h"
extern "C" void func_0896C314(int);
extern "C" void InstallNotice_Open(InstallNotice* o, int skip){ if (!skip) Surface_SetResource(((char *)&o->surface), 0x1340059); o->state = 1; func_0896C314(1); Se_Play(7); }
