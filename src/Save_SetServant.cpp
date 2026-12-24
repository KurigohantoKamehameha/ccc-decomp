#include "game/funcs.h"
#include "game/save.h"

extern "C" {
extern void *CharaParam_FindIndex(int);
extern void Save_RecalcParams(int);
extern void Save_FillServantHpMp(void);

void Save_SetServant(int id)
{
    Save *s = &g_Save;
    s->servantId = id;
    s->chosenServantId = id;
    void *p = CharaParam_FindIndex(id);
    ServantParam_Copy(s->servantParam, p, s->servantLevel);
    Save_RecalcParams(s->servantLevel);
    Save_FillServantHpMp();
}
}
