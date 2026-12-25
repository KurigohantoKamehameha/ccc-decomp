#include "game/actor_params.h"
#include "game/libc_funcs.h"
#include "game/save.h"
#include "game/save_globals.h"
#include "game/servant_param_funcs.h"
#include "game/servant_param_globals.h"

extern "C" {
extern int D_08B2A6A0;
extern int D_08B5C724;
}

void ServantParam_StaticInit(void)
{
    ServantParam_Ctor((ServantParam *)((((unsigned char *)&g_Save)) + 0xEB0));
    ServantParam_Ctor((ServantParam *)&g_SnapshotServantParam);
    ServantParam_Ctor((ServantParam *)&D_08B2A6A0);
    ServantParam_Ctor((ServantParam *)&D_08B5C724);
}

unsigned int ServantParam_Copy(ServantParam *servantParam, unsigned int param_2, unsigned int level)
{
    int new_var;
    new_var = 0x46;
    memcpy(servantParam, (void *)(g_ServantParamTbl + ((param_2 + (-0x28)) * new_var)), 0x46);
    ServantParam_SetLevel(level, servantParam);
    return 1;
}

void ServantParam_SetLevel(int level, ServantParam *params)
{
    int hp;
    int mp;
    int levelsAboveOne;

    levelsAboveOne = (int)((unsigned int)level - 1u);
    if (params != 0) {
        if (levelsAboveOne < 0) {
            levelsAboveOne = 0;
        }
        hp = (int)((float)params->baseHp + ((float)((int)((unsigned int)levelsAboveOne * params->hpGrowth)) / 100.0f));
        params->maxHp = hp;
        mp = (int)((float)params->baseMp + ((float)((int)((unsigned int)levelsAboveOne * params->mpGrowth)) / 100.0f));
        params->hp = hp;
        params->maxMp = mp;
        params->mp = mp;
        params->strength = (int)((float)params->baseStrength +
                                 ((float)((int)((unsigned int)levelsAboveOne * params->strengthGrowth)) / 100.0f));
        params->endurance = (int)((float)params->baseEndurance +
                                  ((float)((int)((unsigned int)levelsAboveOne * params->enduranceGrowth)) / 100.0f));
        params->agility = (int)((float)params->baseAgility +
                                ((float)((int)((unsigned int)levelsAboveOne * params->agilityGrowth)) / 100.0f));
        params->magic = (int)((float)params->baseMagic +
                              ((float)((int)((unsigned int)levelsAboveOne * params->magicGrowth)) / 100.0f));
        params->luck = (short)(int)((float)params->baseLuck +
                                    ((float)((int)((unsigned int)levelsAboveOne * params->luckGrowth)) / 100.0f));
    }
}

ServantParam *ServantParam_Ctor(ServantParam *param)
{
    param->flags = 0;
    return param;
}
