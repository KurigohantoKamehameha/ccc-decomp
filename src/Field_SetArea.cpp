#include "game/field_funcs.h"
#include "game/tex_bank_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Field_SetArea(int arg0)
{
    int temp_v0;

    if (arg0 != -1) {
        temp_v0 = Field_Get();
        if (temp_v0 != 0) {
            (*(int *)((char *)temp_v0 + 0x50)) = arg0;
            if ((arg0 == 0x20) || (arg0 == 0x21)) {
                TexBank_SetUseEdram(0);
            } else {
                TexBank_SetUseEdram(1);
            }
            (*(int *)((char *)temp_v0 + 0x4C)) = 1;
        }
    }
}

#ifdef __cplusplus
}
#endif
