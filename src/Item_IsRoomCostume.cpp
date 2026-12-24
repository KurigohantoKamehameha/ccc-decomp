typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
extern s32 g_RoomCostumes0;
extern s32 g_RoomCostumes1;

s32 Item_IsRoomCostume(s32 arg0, s32 arg1, s32 arg2) {
    s32 *var_a1;
    s32 *var_a1_2;
    s32 temp_a0;
    u32 var_a2;
    u32 var_a2_2;

    temp_a0 = (arg0 << 0x10) | arg1;
    if (arg2 == 0) {
        var_a2 = 0;
        var_a1 = &g_RoomCostumes0;
loop_2:
        var_a2 += 1;
        if (*var_a1 != temp_a0) {
            var_a1 += 1;
            if (var_a2 >= 5U) {

                return 0;
            }
            goto loop_2;
        }
        return 1;
    }
    if (arg2 == 1) {
        var_a2_2 = 0;
        var_a1_2 = &g_RoomCostumes1;
loop_8:
        var_a2_2 += 1;
        if (*var_a1_2 != temp_a0) {
            var_a1_2 += 1;
            if (var_a2_2 >= 5U) {

                return 0;
            }
            goto loop_8;
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
