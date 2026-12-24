#include "game/funcs.h"
#include "game/protos.h"
#include "game/skill_icon.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void SkillIcon_PlayOut(SkillIcon *icon)
{
    s32 temp_a1;

    temp_a1 = icon->layout.motion;
    if ((temp_a1 == 9) || (temp_a1 == 0xB)) {
        Layout_PlayMotion(((void *)((char *)&icon->layout)), 0xA, 1, 0);
    }
}

#ifdef __cplusplus
}
#endif
