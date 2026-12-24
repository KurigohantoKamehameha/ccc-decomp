#include "game/funcs.h"

extern "C" {
int BattleEffect_GetField(...);

void HouguField_ShowShape(int param_1, unsigned int name, unsigned char show)
{
    int *piVar1;

    piVar1 = (int *)BattleEffect_GetField(1);
    if (piVar1 != (int *)0x0) {
        Model_ShowMesh(*piVar1 + param_1 * 0x6c0 + 0x10, (void *)name, show);
    }
    return;
}
}
