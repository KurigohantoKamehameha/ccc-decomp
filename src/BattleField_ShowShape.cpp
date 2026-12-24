#include "game/funcs.h"

extern "C" {
unsigned int BattleEffect_GetField(unsigned int param_1);

void BattleField_ShowShape(int param_1, unsigned int name, unsigned char param_3)
{
    unsigned int new_var2;
    int *new_var;
    int *piVar1;
    new_var2 = BattleEffect_GetField(0);
    new_var = (int *)new_var2;
    piVar1 = new_var;
    if (piVar1 != ((int *)0x0)) {
        Model_ShowMesh(((*piVar1) + (param_1 * 0x6c0)) + 0x10, (void *)name, (0, param_3));
    }
    return;
}
}
