#include "game/effect_model_funcs.h"
#include "game/effect_pack_funcs.h"

extern "C" {
void EffectPack_PrepareModels(EffectPack *effectPack)
{
    unsigned char bVar1;
    void *p0;
    int iVar2;
    int new_var;
    if (((int)effectPack) != 0) {
        bVar1 = *((unsigned char *)(((int)effectPack) + 0x20));
        new_var = (new_var < ((int)((unsigned int)bVar1))) * 0;
        new_var = new_var;
        iVar2 = new_var;
        if (new_var < bVar1) {
            do {
                p0 = *((void **)((*((int *)(((int)effectPack) + 0x10))) + iVar2));
                if (p0 != (void *)0x0) {
                    EffectModel_Prepare((EffectModel *)p0);
                }
                new_var = new_var + 1;
                iVar2 = iVar2 + 4;
            } while (new_var < ((int)((unsigned int)bVar1)));
        }
    }
    return;
}
}
