#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_anim_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void BgField_UpdateModels(BgField *bgField)
{
    int *temp_a1;
    int temp_a0;
    int var_s1;
    int var_s2;

    var_s2 = 0;
    var_s1 = 0;
    do {
        temp_a1 = (int *)((*(int *)((char *)bgField + 8)) + var_s1);
        temp_a0 = *temp_a1;
        if ((temp_a0 & 1) && !(temp_a0 & 0x20)) {
            PaletteAnim_Update((PaletteAnim *)((int *)((signed char *)temp_a1 + 0x280)));
            Model_Update((Model *)(void *)((*(int *)((char *)bgField + 8)) + var_s1 + 0x10));
        }
        var_s2 += 1;
        var_s1 += 0x6C0;
    } while (var_s2 < 5);
}

#ifdef __cplusplus
}
#endif
