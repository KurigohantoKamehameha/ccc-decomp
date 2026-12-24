#include "game/servant_param_funcs.h"
#include "game/save_globals.h"
#include "game/save.h"

extern "C" {
extern int D_08B2A6A0;
extern int D_08B5C724;

void ServantParam_StaticInit(void)
{
    ServantParam_Ctor((ServantParam *)((((unsigned char *)&g_Save)) + 0xEB0));
    ServantParam_Ctor((ServantParam *)&g_SnapshotServantParam);
    ServantParam_Ctor((ServantParam *)&D_08B2A6A0);
    ServantParam_Ctor((ServantParam *)&D_08B5C724);
}
}
