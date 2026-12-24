#include "game/save.h"
#include "game/chara_param_funcs.h"
#include "game/save_funcs.h"
#include "game/servant_param_funcs.h"

extern "C" {
void Save_SetServant(int id)
{
    Save *s = &g_Save;
    s->servantId = id;
    s->chosenServantId = id;
    void *p = (void *)CharaParam_FindIndex(id);
    ServantParam_Copy((ServantParam *)s->servantParam, (unsigned int)p, s->servantLevel);
    Save_RecalcParams(s->servantLevel);
    Save_FillServantHpMp();
}
}
