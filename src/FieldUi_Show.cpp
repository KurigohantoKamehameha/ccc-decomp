#include "game/funcs.h"
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 TimeIcon_Get();
M2C_UNK TimeIcon_Show(s32);
M2C_UNK TimeIcon_Hide(s32);
M2C_UNK DungeonHud_Show();
M2C_UNK DungeonHud_Hide();
M2C_UNK DungeonHud_PlayMotion2();
s32 BgField_IsDungeon(s32);

void FieldUi_Show(void)
{
    s32 temp_s0;
    s32 temp_v0;

    temp_v0 = BgField_Get();
    if (temp_v0 != 0) {
        temp_s0 = TimeIcon_Get();
        if (BgField_IsDungeon(temp_v0) != 0) {
            DungeonHud_Show();
            DungeonHud_PlayMotion2();
            if (temp_s0 != 0) {
                TimeIcon_Hide(temp_s0);
            }
        } else {
            DungeonHud_Hide();
            if (temp_s0 != 0) {
                TimeIcon_Show(temp_s0);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
