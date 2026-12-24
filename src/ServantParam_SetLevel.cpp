#include "game/actor_params.h"
#include "game/servant_param_funcs.h"

extern "C" {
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
}
