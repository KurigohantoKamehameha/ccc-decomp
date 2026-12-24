#include "game/effect_name_funcs.h"
#include "game/effect_system_funcs.h"

extern "C" {
typedef int code(...);

void *EffectSystem_CreateWithCallback(unsigned int param_1, int param_2, unsigned char *param_3)
{
    char *pcVar1;
    void *pvVar2;

    pcVar1 = (char *)EffectName_FromId(param_1);
    pvVar2 = (void *)EffectSystem_CreateByName(pcVar1, param_2);
    if (pvVar2 != (void *)0x0) {
        *(unsigned int *)((int)pvVar2 + 0x160) = param_1;
    }
    if (param_3 != (unsigned char *)0x0) {
        (*(code *)param_3)(pvVar2);
    }
    return pvVar2;
}
}
