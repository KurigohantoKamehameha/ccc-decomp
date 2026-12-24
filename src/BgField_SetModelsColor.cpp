#include "game/bg_field_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void BgField_SetModelsColor(BgField *bgField, int arg1)
{
    int var_a3;
    int var_t0;
    void *temp_a2;

    var_t0 = 0;
    if ((*(int *)((char *)bgField + 8)) != 0) {
        var_a3 = 0;
        do {
            temp_a2 = (void *)((*(int *)((char *)bgField + 8)) + var_a3);
            if ((*(int *)((char *)temp_a2 + 0)) & 1) {
                (*(int *)((char *)temp_a2 + 0x1F0)) = arg1;
                (*(int *)((char *)temp_a2 + 0x10)) = (int)((*(int *)((char *)temp_a2 + 0x10)) | 0x80);
            }
            var_t0 += 1;
            var_a3 += 0x6C0;
        } while (var_t0 < 5);
    }
}

#ifdef __cplusplus
}
#endif
