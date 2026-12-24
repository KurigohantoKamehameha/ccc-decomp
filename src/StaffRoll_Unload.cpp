#include "game/funcs.h"
#include "game/protos.h"
#include "game/staff_roll.h"

#ifdef __cplusplus
extern "C" {
#endif
int Effect_Delete(int);
int EffectSystem_IsOpen();
int EffectSystem_Close();
int EffectSystem_RemovePack(int);
int StaffRoll_SetState(void *, int *, int);
extern int StaffRoll_ReleasePack_method;
extern int g_StaffRollEffectPack;

void StaffRoll_Unload(StaffRoll *roll)
{
    int temp_a0;
    unsigned int var_s3;
    void *var_s2;

    Layout_Release(((void *)((char *)&roll->layoutB0)));
    Layout_Release(((void *)((char *)&roll->layout)));
    if (EffectSystem_IsOpen() != 0) {
        EffectSystem_Close();
    }
    var_s3 = 0;
    var_s2 = roll;
    do {
        temp_a0 = (*(int *)((char *)var_s2 + 0x130));
        if (temp_a0 != 0) {
            Effect_Delete(temp_a0);
            (*(int *)((char *)var_s2 + 0x130)) = 0;
        }
        var_s3 += 1;
        var_s2 = (void *)((signed char *)var_s2 + 4);
    } while (var_s3 < 7U);
    if (g_StaffRollEffectPack != 0) {
        EffectSystem_RemovePack(g_StaffRollEffectPack);
        File_Free(g_StaffRollEffectPack);
    }
    TexBank_Free(0x198);
    TexBank_Free(0x197);
    TexBank_Free(0x196);
    ResTable_Remove(0x445);
    LayoutRes_Unload(0x449);
    LayoutRes_Unload(0x446);
    StaffRoll_SetState(((void *)((char *)&roll->state)), &StaffRoll_ReleasePack_method, 0);
}

#ifdef __cplusplus
}
#endif
