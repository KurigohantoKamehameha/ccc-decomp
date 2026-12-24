#include "game/funcs.h"

extern "C" {
void BgField_SetShapeVisible(int param_1, int param_2, unsigned int param_3, unsigned char param_4)

{
    unsigned int *puVar1;

    puVar1 = (unsigned int *)(*(int *)(param_1 + 8) + param_2 * 0x6c0);
    if ((puVar1 != (unsigned int *)0x0) && ((*puVar1 & 1) != 0)) {
        Model_ShowMesh((int)(puVar1 + 4), (void *)param_3, param_4);
    }
    return;
}
}
