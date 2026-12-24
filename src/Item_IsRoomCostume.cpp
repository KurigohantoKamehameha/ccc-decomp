#include "game/item_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_RoomCostumes0;
extern int g_RoomCostumes1;

int Item_IsRoomCostume(int arg0, int arg1, int arg2)
{
    int *var_a1;
    int *var_a1_2;
    int temp_a0;
    unsigned int var_a2;
    unsigned int var_a2_2;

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
