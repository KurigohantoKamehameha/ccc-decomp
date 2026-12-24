#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif

void BattleEffectLoader_ReleaseHouguFields(int arg0)
{
    int temp_a0;
    int var_s1;
    void *var_s0;

    var_s1 = 1;
    var_s0 = arg0 + 4;
    do {
        temp_a0 = (*(int *)((char *)var_s0 + 0x390));
        if (temp_a0 != 0) {
            FieldMap_ReleasePak(temp_a0);
        }
        var_s1 += 1;
        var_s0 += 4;
    } while (var_s1 < 3);
}

#ifdef __cplusplus
}
#endif
