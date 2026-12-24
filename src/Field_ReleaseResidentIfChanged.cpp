#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Field_ReleaseResidentData(void);
s32 Area_IsDungeon(s32);
s32 Area_UsesDungeonPaks(s32);

void Field_ReleaseResidentIfChanged(void) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s1 = M2C_FIELD(Field_Get(), s32 *, 0x50);
    temp_s0 = BgField_Get();
    if ((Area_IsDungeon(temp_s1) != 0) || (Area_UsesDungeonPaks(temp_s1) != 0)) {
        if ((temp_s0 != 0) && (M2C_FIELD(temp_s0, s32 *, 0x1AC) != 1)) {
            Field_ReleaseResidentData();
            Field_ReleaseResidentPak();
        }
    } else if ((temp_s0 != 0) && (M2C_FIELD(temp_s0, s32 *, 0x1AC) == 1)) {
        Field_ReleaseResidentData();
        Field_ReleaseResidentPak();
    }
}

#ifdef __cplusplus
}
#endif
