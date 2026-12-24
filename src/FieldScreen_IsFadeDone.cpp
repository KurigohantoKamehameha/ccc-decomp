#include "game/field_funcs.h"
#include "game/field_screen_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int FieldScreen_IsFadeDone(int arg0, int arg1, int arg2, int arg3)
{
    int temp_v0;
    void *temp_a0;
    void *temp_a0_2;

    temp_v0 = Field_GetScript();
    if (temp_v0 != 0) {
        temp_a0_2 = (*(void **)((char *)((*(void **)((char *)temp_v0 + 0xD4))) + 0x88));
        if ((*(int *)((char *)temp_a0_2 + 0x8C50)) & 1) {
            temp_a0 = ((void *)((signed char *)temp_a0_2 + 0x8AC0));
            return (*(int *)((char *)temp_a0 + 0x194)) == ((*(int *)((char *)temp_a0 + 0x198)) << 8);
        }
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
