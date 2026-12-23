#include "game/funcs.h"
#include "game/protos.h"
#include "game/install_notice.h"
extern "C" char D_08A2CFF0[];
extern "C" void InstallNotice_Dtor(InstallNotice* o, int flag){ if (o) { o->vtable = D_08A2CFF0; o->done = 1; Surface_Dtor(((char *)&o->surface), 2); List_Release(o, 0); if (flag & 1) Mem_Free(o); } }
