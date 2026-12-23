#include "game/funcs.h"
struct S0 { char pad0[0x7C]; int f7C; };
typedef struct S_func_088CA794_p0 { signed char pad0[0x304]; int f304; int f308; } S_func_088CA794_p0;
int DungeonSelect_GetFloor(S_func_088CA794_p0 *p0, int p1) {
    int temp_a0;
    struct S0 *temp_s0;

    if ((p1 < 0) || (p1 >= p0->f308) || ((temp_s0 = p0->f304 + (p1 * 0x90), temp_a0 = temp_s0->f7C, (temp_a0 >= 0)) && (Flag_Get(temp_a0) == 0))) {
        return 0;
    }
    return (int) temp_s0;
}
