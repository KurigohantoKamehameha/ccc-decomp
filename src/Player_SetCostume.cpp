#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Actor_SetCostumeTextures(void *, int, int);
void Actor_SetCostumeTextures3(void *, int, int, int);
extern M2C_UNK s_player;

void Player_SetCostume(s32 costumePart0, s32 costumePart1, s32 costumePart2)
{
    s32 temp_a1;
    s32 temp_v0;

    temp_v0 = Actor_FindByName((s32) &s_player);
    if (temp_v0 != 0) {
        temp_a1 = M2C_FIELD(temp_v0, s32 *, 0x14);
        switch (temp_a1) {
        case 0:
            Actor_SetCostumeTextures((void *) temp_v0, costumePart0, costumePart1);
            break;
        case 1:
            Actor_SetCostumeTextures3((void *) temp_v0, costumePart0, costumePart1, costumePart2);
            break;
        }
    }
    g_Save.costumePart0 = costumePart0;
    g_Save.costumePart1 = costumePart1;
    g_Save.costumePart2 = costumePart2;
}

#ifdef __cplusplus
}
#endif
