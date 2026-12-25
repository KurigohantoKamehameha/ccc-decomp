#include "game/battle_effect_loader_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FieldMap_RestoreBloom(int, int, int);

void BattleEffectLoader_RestoreFieldBloom(int arg0, int arg1, int arg2)
{
    int temp_a0;
    int temp_a1;
    int temp_a2;

    temp_a2 = arg1 < 3;
    if (arg1 >= 0) {
        temp_a1 = arg1 * 4;
        if (temp_a2 != 0) {
            temp_a0 = (*(int *)((char *)((arg0 + temp_a1)) + 0x390));
            if (temp_a0 != 0) {
                FieldMap_RestoreBloom(temp_a0, temp_a1, temp_a2);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
