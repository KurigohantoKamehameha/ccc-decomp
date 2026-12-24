#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/option_menu.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK OptionMenu_SetStageParts(void *);
s32 Binder_IsSwitching();
M2C_UNK Binder_UseSavedData(s32);
M2C_UNK OptionMenu_SetState(void *, M2C_UNK *, M2C_UNK);
M2C_UNK OptionMenu_SetPhase(void *, M2C_UNK);
extern M2C_UNK OptionMenu_Unload_method;

void OptionMenu_UpdateClose(OptionMenu *menu)
{
    s32 temp_a0;

    temp_a0 = menu->state.phase;
    switch (temp_a0) {
    case 0:
        Layout_PlayMotion(((void *)((char *)&menu->layout)), 1, 1, 0);
        OptionMenu_SetPhase(((void *)((char *)&menu->state)), 1);
        Binder_UseSavedData((g_Save.config.f58 != 0) & 0xFF);
        break;
    case 1:
        if ((Layout_IsMotionStop(((void *)((char *)&menu->layout))) != 0) && (Binder_IsSwitching() == 0)) {
            OptionMenu_SetState(((void *)((char *)&menu->state)), &OptionMenu_Unload_method, 0);
        }
        break;
    }
    OptionMenu_SetStageParts(menu);
}

#ifdef __cplusplus
}
#endif
