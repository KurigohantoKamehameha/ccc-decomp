#include "game/game_camera_funcs.h"

extern "C" {
void GameCamera_ClearShotBlends(void *arg0)
{
    unsigned int var_a1_2;
    int new_var;
    unsigned int var_a3;
    void *var_a0;
    void *var_a1;
    var_a0 = arg0;
    var_a3 = 0;
    new_var = -1;
    var_a1 = var_a0;
    do {
        *((int *)(((signed char *)var_a1) + 0x448)) = new_var;
        var_a3 += 1;
        var_a1 = (void *)(((signed char *)var_a1) + 4);
    } while (var_a3 < 8U);
    var_a1_2 = 0;
    do {
        *((float *)(((signed char *)var_a0) + 0x468)) = 0.25f;
        var_a1_2 += 1;
        var_a0 = (void *)(((signed char *)var_a0) + 4);
    } while (var_a1_2 < 8U);
}
}
